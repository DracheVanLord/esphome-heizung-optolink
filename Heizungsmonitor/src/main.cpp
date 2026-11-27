#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_timer.h>
#include <esp_system.h>
#include <LittleFS.h>
#include <esp_partition.h>
#include <time.h>
#include "dashboard.h"
#include "dashboard_gzip.h"

#if __has_include("wifi_secrets.h")
#include "wifi_secrets.h"
#else
#include "wifi_secrets.example.h"
#endif

#include "govee.h"
#include "network_io.h"
#include "hardware.h"
#include "sd_format.h"
#include "sd_probe.h"
#include "diagnostics.h"
#include "realtime.h"

BoundedWebServer server(80);
GoveeReceiver govee;

bool online = false;
uint32_t lastAttempt = 0;
uint32_t lastLoopAt = 0, maxLoopPauseMs = 0, lastConsoleStatusAt = 0;

void sendState() {
    char status[256];
    snprintf(status, sizeof(status), "{\"uptime\":%llu,\"rssi\":%ld,\"heap\":%u,\"minHeap\":%u,"
             "\"resetReason\":%u,\"maxLoopPauseMs\":%lu,\"networkWriteAborts\":%lu}",
             static_cast<unsigned long long>(esp_timer_get_time() / 1000000ULL),
             static_cast<long>(WiFi.RSSI()), ESP.getFreeHeap(), ESP.getMinFreeHeap(),
             unsigned(esp_reset_reason()), (unsigned long)maxLoopPauseMs, (unsigned long)networkWriteAborts);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", status);
}

struct RoomPoint {
    uint32_t seconds;
    int16_t temperature;
    uint16_t humidity;
};

constexpr size_t roomCapacity = 2880;
RoomPoint roomHistory[roomCapacity];
size_t roomNext = 0, roomCount = 0;
int64_t lastStoredPacket = 0;
constexpr uint32_t earliestValidTime = 1704067200;
constexpr size_t segmentCapacity = roomCapacity / 2;
const char* const segments[] = {"/room-a.bin", "/room-b.bin"};
size_t segmentCounts[2]{};
int activeSegment = 0;
bool storageReady = false;

void addRoomPoint(const RoomPoint& point) {
    roomHistory[roomNext] = point;
    roomNext = (roomNext + 1) % roomCapacity;
    if (roomCount < roomCapacity) ++roomCount;
}

uint32_t latestRoomTime() {
    return roomCount ? roomHistory[(roomNext + roomCapacity - 1) % roomCapacity].seconds : 0;
}

void loadRoomHistory() {
    storageReady = LittleFS.begin();
    if (!storageReady) {
        const auto* partition = esp_partition_find_first(ESP_PARTITION_TYPE_DATA,
                                                        ESP_PARTITION_SUBTYPE_DATA_SPIFFS, "spiffs");
        // Only initialize an unused partition. Leave existing files intact on mount errors.
        bool blank = partition != nullptr;
        uint8_t block[256];
        for (size_t offset = 0; blank && offset < partition->size; offset += sizeof(block)) {
            blank = esp_partition_read(partition, offset, block, sizeof(block)) == ESP_OK;
            for (const auto byte : block) blank = blank && byte == 0xff;
        }
        if (blank && LittleFS.format()) storageReady = LittleFS.begin();
    }
    if (!storageReady) {
        Serial.println("Raumverlauf: LittleFS konnte nicht gestartet werden.");
        return;
    }
    RoomPoint first[2]{};
    for (int i = 0; i < 2; ++i) {
        auto file = LittleFS.open(segments[i], FILE_READ);
        if (file) file.read(reinterpret_cast<uint8_t*>(&first[i]), sizeof(RoomPoint));
    }
    const int oldest = first[0].seconds <= first[1].seconds ? 0 : 1;
    for (int i : {oldest, 1 - oldest}) {
        auto file = LittleFS.open(segments[i], FILE_READ);
        if (!file) continue;
        RoomPoint point;
        while (segmentCounts[i] < segmentCapacity &&
               file.read(reinterpret_cast<uint8_t*>(&point), sizeof(point)) == sizeof(point)) {
            ++segmentCounts[i];
            if (point.seconds >= earliestValidTime && point.seconds > latestRoomTime()) {
                addRoomPoint(point);
                activeSegment = i;
            }
        }
    }
}

bool persistRoomPoint(const RoomPoint& point) {
    if (!storageReady) return false;
    const int previous = activeSegment;
    const bool rotate = segmentCounts[previous] >= segmentCapacity;
    const int target = rotate ? 1 - previous : previous;
    auto file = LittleFS.open(segments[target], rotate ? FILE_WRITE : FILE_APPEND);
    if (!file || file.write(reinterpret_cast<const uint8_t*>(&point), sizeof(point)) != sizeof(point)) {
        return false;
    }
    file.close();
    activeSegment = target;
    if (rotate) segmentCounts[target] = 0;
    ++segmentCounts[target];
    return true;
}

#if __has_include("room_import.local.h")
#include "room_import.local.h"
#endif

void importRoomHistory() {
#ifdef ROOM_IMPORT_AVAILABLE
    if (!storageReady) return;
    for (const auto& point : importedRoomPoints) {
        if (point.seconds <= latestRoomTime()) continue;
        if (!persistRoomPoint(point)) break;
        addRoomPoint(point);
    }
#endif
}

void recordRoom() {
    const auto room = govee.latest();
    if (!room.received || room.received == lastStoredPacket) return;
    const time_t now = time(nullptr);
    if (now < earliestValidTime) return;
    const auto seconds = static_cast<uint32_t>(now - (esp_timer_get_time() - room.received) / 1000000);
    if (seconds < earliestValidTime || seconds < latestRoomTime() + 60) return;
    logCsv(seconds, "govee", "room_temperature", room.temperature / 100.0, "degC");
    logCsv(seconds, "govee", "room_humidity", room.humidity / 100.0, "pct");
    const RoomPoint point{seconds, static_cast<int16_t>(room.temperature), static_cast<uint16_t>(room.humidity)};
    if (!persistRoomPoint(point)) Serial.println("Raumverlauf: Messpunkt nur im RAM gespeichert.");
    addRoomPoint(point);
    lastStoredPacket = room.received;
}

void sendRoomHistory() {
    char part[768];
    size_t used = snprintf(part, sizeof(part), "{\"clockReady\":%s,\"storageReady\":%s,\"rows\":[",
                           time(nullptr) >= earliestValidTime ? "true" : "false",
                           storageReady ? "true" : "false");
    server.sendHeader("Cache-Control", "no-store");
    size_t contentLength = used + 2;
    for (size_t i = 0; i < roomCount; ++i) {
        const auto& point = roomHistory[(roomNext + roomCapacity - roomCount + i) % roomCapacity];
        contentLength += snprintf(nullptr, 0, "%s[%lu,%d,%u]", i ? "," : "",
            static_cast<unsigned long>(point.seconds), static_cast<int>(point.temperature),
            static_cast<unsigned>(point.humidity));
    }
    server.setContentLength(contentLength);
    server.send(200, "application/json", "");
    for (size_t i = 0; i < roomCount && server.client().connected(); ++i) {
        const auto& point = roomHistory[(roomNext + roomCapacity - roomCount + i) % roomCapacity];
        if (used + 48 >= sizeof(part)) {
            server.sendContent(part, used);
            used = 0;
        }
        used += snprintf(part + used, sizeof(part) - used, "%s[%lu,%d,%u]", i ? "," : "",
                         static_cast<unsigned long>(point.seconds), point.temperature,
                         static_cast<unsigned>(point.humidity));
    }
    server.sendContent(part, used);
    server.sendContent("]}");
}

void sendRoom() {
    const auto room = govee.latest();
    char json[256];
    if (room.received) {
        snprintf(json, sizeof(json),
                 "{\"scanning\":true,\"address\":\"%s\",\"temperature\":%.2f,\"humidity\":%.2f,"
                 "\"battery\":%d,\"rssi\":%d,\"age\":%lld,\"packets\":%u,\"readings\":%u}",
                 room.address, room.temperature / 100.0, room.humidity / 100.0,
                 room.battery, room.rssi, static_cast<long long>((esp_timer_get_time() - room.received) / 1000000),
                 govee.packets(), govee.readings());
    } else {
        snprintf(json, sizeof(json), "{\"scanning\":true,\"packets\":%u,\"readings\":0}", govee.packets());
    }
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", json);
}

void setup() {
    Serial.begin(115200);
    Serial.println("\nHeizungsmonitor | Hardware-Firmware 2.0");
    Serial.printf("Neustartgrund (ESP-IDF): %u\n", unsigned(esp_reset_reason()));
    if (!WIFI_SSID[0]) {
        Serial.println("WLAN fehlt: include/wifi_secrets.h erstellen und neu flashen.");
        return;
    }
    server.on("/", HTTP_GET, [] {
        String encodings = server.header("Accept-Encoding");
        encodings.toLowerCase();
        encodings.replace(" ", "");
        encodings.replace("\t", "");
        bool gzip = false;
        for (int start = 0; start < int(encodings.length());) {
            int end = encodings.indexOf(',', start);
            if (end < 0) end = encodings.length();
            const String token = encodings.substring(start, end);
            if (token == "gzip" || token.startsWith("gzip;")) {
                const int quality = token.indexOf(";q=");
                gzip = quality < 0 || token.substring(quality + 3).toFloat() > 0;
                break;
            }
            start = end + 1;
        }
        server.sendHeader("Vary", "Accept-Encoding");
        if (gzip) {
            server.sendHeader("Content-Encoding", "gzip");
            sendBuffer(server, "text/html; charset=utf-8", reinterpret_cast<const char*>(DASHBOARD_GZIP), sizeof(DASHBOARD_GZIP));
        } else {
            sendBuffer(server, "text/html; charset=utf-8", DASHBOARD, strlen(DASHBOARD));
        }
    });
    server.on("/api/status", HTTP_GET, sendState);
    server.on("/api/room", HTTP_GET, sendRoom);
    server.on("/api/room/history", HTTP_GET, sendRoomHistory);
    server.on("/api/hardware", HTTP_GET, [] { sendHardware(server); });
    server.on("/api/diagnostics", HTTP_GET, [] { sendDiagnostics(server, govee, storageReady); });
    server.on("/api/hardware/history", HTTP_GET, [] { sendHardwareHistory(server); });
    server.on("/api/export", HTTP_GET, [] { exportCsv(server); });
    registerSdFormatRoutes(server);
    registerSdProbeRoutes(server);
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    WiFi.setHostname("heizungsmonitor");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    lastAttempt = millis();
    configTime(0, 0, "pool.ntp.org", "time.cloudflare.com");
    initializeHardware();
    loadRoomHistory();
    importRoomHistory();
    Serial.println("WLAN-Verbindung gestartet.");
    Serial.println(govee.begin() ? "Bluetooth-Scan gestartet." : "Bluetooth-Scan fehlgeschlagen.");
    Serial.printf("Freier Heap nach Hardware-Start: %u Bytes\n", ESP.getFreeHeap());
    if (expectSdCard && !sdReady) beginSdProbe();
}

void loop() {
    const uint32_t loopAt = millis();
    if (lastLoopAt) maxLoopPauseMs = std::max(maxLoopPauseMs, uint32_t(loopAt - lastLoopAt));
    lastLoopAt = loopAt;
    finishSdFormat();
    finishSdProbe();
    govee.tick();
    heating.tick();
    if (!heating.busy()) {
        probe1.tick();
        probe2.tick();
        recordRoom();
        collectHardwareHistory();
        logHardware();
    }
    if (WIFI_SSID[0]) {
        const bool connected = WiFi.status() == WL_CONNECTED;
        if (connected && !online) {
            server.begin();
            beginRealtime();
            Serial.print("Dashboard: http://");
            Serial.println(WiFi.localIP());
        } else if (!connected && online) {
            realtime.close();
            server.stop();
            Serial.println("WLAN getrennt.");
        }
        online = connected;
        if (online) {
            const auto& latest = roomHistory[(roomNext + roomCapacity - 1) % roomCapacity];
            tickRealtime(govee, storageReady, roomCount ? latest.seconds : 0, latest.temperature, latest.humidity);
            server.handleClient();
        } else if (millis() - lastAttempt >= 30000UL) {
            lastAttempt = millis();
            Serial.printf("WLAN-Status %d. Neuer Verbindungsversuch.\n", WiFi.status());
            WiFi.reconnect();
        }
    }
    if (millis() - lastConsoleStatusAt >= 15000) {
        lastConsoleStatusAt = millis();
        Serial.printf("System: uptime=%llu s, heap=%u, wifi=%d, maxLoop=%lu ms, sendAborts=%lu\n",
            (unsigned long long)(esp_timer_get_time() / 1000000ULL), ESP.getFreeHeap(), int(WiFi.status()),
            (unsigned long)maxLoopPauseMs, (unsigned long)networkWriteAborts);
    }
    delay(2);
}
