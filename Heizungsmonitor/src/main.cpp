#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_timer.h>
#include "history.h"
#include "dashboard.h"

#if __has_include("wifi_secrets.h")
#include "wifi_secrets.h"
#else
#include "wifi_secrets.example.h"
#endif

#include "govee.h"

WebServer server(80);
GoveeReceiver govee;

bool online = false;
uint32_t lastAttempt = 0;

void sendState() {
    char status[96];
    snprintf(status, sizeof(status), "{\"uptime\":%llu,\"rssi\":%ld}",
             static_cast<unsigned long long>(esp_timer_get_time() / 1000000ULL),
             static_cast<long>(WiFi.RSSI()));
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

void recordRoom() {
    const auto room = govee.latest();
    if (!room.received || room.received == lastStoredPacket) return;
    const auto seconds = static_cast<uint32_t>(room.received / 1000000);
    if (roomCount && seconds - roomHistory[(roomNext + roomCapacity - 1) % roomCapacity].seconds < 60) return;
    roomHistory[roomNext] = {seconds, static_cast<int16_t>(room.temperature), static_cast<uint16_t>(room.humidity)};
    roomNext = (roomNext + 1) % roomCapacity;
    if (roomCount < roomCapacity) ++roomCount;
    lastStoredPacket = room.received;
}

void sendRoomHistory() {
    char part[768];
    size_t used = snprintf(part, sizeof(part), "{\"uptime\":%llu,\"rows\":[",
                           static_cast<unsigned long long>(esp_timer_get_time() / 1000000));
    server.sendHeader("Cache-Control", "no-store");
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "application/json", "");
    for (size_t i = 0; i < roomCount; ++i) {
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
    server.sendContent("");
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
    Serial.println("\nHeizungsmonitor | SIMULATION");
    if (!WIFI_SSID[0]) {
        Serial.println("WLAN fehlt: include/wifi_secrets.h erstellen und neu flashen.");
        return;
    }
    server.on("/", HTTP_GET, [] {
        server.send_P(200, PSTR("text/html; charset=utf-8"), DASHBOARD);
    });
    server.on("/api/status", HTTP_GET, sendState);
    server.on("/api/room", HTTP_GET, sendRoom);
    server.on("/api/room/history", HTTP_GET, sendRoomHistory);
    server.on("/api/history", HTTP_GET, [] {
        server.send_P(200, PSTR("application/json; charset=utf-8"), HISTORY);
    });
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    WiFi.setHostname("heizungsmonitor");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    lastAttempt = millis();
    Serial.println("WLAN-Verbindung gestartet.");
    Serial.println(govee.begin() ? "Bluetooth-Scan gestartet." : "Bluetooth-Scan fehlgeschlagen.");
}

void loop() {
    govee.tick();
    recordRoom();
    if (WIFI_SSID[0]) {
        const bool connected = WiFi.status() == WL_CONNECTED;
        if (connected && !online) {
            server.begin();
            Serial.print("Dashboard: http://");
            Serial.println(WiFi.localIP());
        } else if (!connected && online) {
            server.stop();
            Serial.println("WLAN getrennt.");
        }
        online = connected;
        if (online) {
            server.handleClient();
        } else if (millis() - lastAttempt >= 30000UL) {
            lastAttempt = millis();
            Serial.printf("WLAN-Status %d. Neuer Verbindungsversuch.\n", WiFi.status());
            WiFi.reconnect();
        }
    }
    delay(2);
}
