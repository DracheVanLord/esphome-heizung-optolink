#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_timer.h>
#include <esp_system.h>
#include <esp_wifi.h>
#include <LittleFS.h>
#include <esp_partition.h>
#include <time.h>
#include "dashboard_gzip.h"
#include "coding_docs_generated.h"

#if __has_include("wifi_secrets.h")
#include "wifi_secrets.h"
#else
#include "wifi_secrets.example.h"
#endif

#include <Preferences.h>
#include <esp_task_wdt.h>
#include "govee.h"
#include "network_io.h"
#include "hardware.h"
#include "sd_format.h"
#include "sd_probe.h"
#include "diagnostics.h"
#include "chip_temperature.h"
static ChipTemperature chipTemperature;
#include "realtime.h"

BoundedWebServer server(80);
GoveeReceiver govee;

SemaphoreHandle_t readingsLock, diskLock;
HeatingMetric liveMetrics[heatingMetricCount];
HeatingReader uartReader(liveMetrics);
std::atomic<int> offsets[2]{};
std::atomic<uint32_t> collectorBeat{0}, writerBeat{0};
std::atomic<uint32_t> wifiLosses{0};
std::atomic<unsigned> wifiLastReason{0};
std::atomic<bool> wifiSocketReset{false};
std::atomic<bool> bleStartFinished{false};
std::atomic<uint32_t> wifiRecoveryStarted{0};
bool pendingStartupSdProbe=false;
uint32_t bootCount=0;
Preferences prefs;
bool online = false;
uint32_t lastAttempt = 0;
uint32_t lastLoopAt = 0, maxLoopPauseMs = 0, lastConsoleStatusAt = 0;

void sendState() {
    wifi_ps_type_t powerSave;
    const int powerSaveMode = esp_wifi_get_ps(&powerSave) == ESP_OK ? int(powerSave) : -1;
    char status[256];
    snprintf(status, sizeof(status), "{\"uptime\":%llu,\"rssi\":%ld,\"heap\":%u,\"minHeap\":%u,"
             "\"resetReason\":%u,\"maxLoopPauseMs\":%lu,\"networkWriteAborts\":%lu,\"wifiPowerSave\":%d}",
             static_cast<unsigned long long>(esp_timer_get_time() / 1000000ULL),
             static_cast<long>(WiFi.RSSI()), ESP.getFreeHeap(), ESP.getMinFreeHeap(),
             unsigned(esp_reset_reason()), (unsigned long)maxLoopPauseMs, (unsigned long)networkWriteAborts, powerSaveMode);
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", status);
}

struct RoomPoint {
    uint32_t seconds;
    int16_t temperature;
    uint16_t humidity;
};

// Older rows are streamed from the existing LittleFS segments on request.
constexpr size_t roomCapacity=128;
RTC_NOINIT_ATTR RoomPoint roomHistory[roomCapacity];
static_assert(sizeof(roomHistory)+sizeof(hardwareHistory)==7168, "Check RTC history budget");
SemaphoreHandle_t roomFilesLock;
uint32_t segmentGeneration[2]{};
size_t roomNext = 0, roomCount = 0;
int64_t lastStoredPacket = 0;
constexpr uint32_t earliestValidTime = recording::firstEpoch;
constexpr size_t segmentCapacity = 1440;
const char* const segments[] = {"/room-a.bin", "/room-b.bin"};
size_t segmentCounts[2]{};
int activeSegment = 0;
bool storageReady = false;

void addRoomPoint(const RoomPoint& point) {
    roomHistory[roomNext]=point;
    roomNext = (roomNext + 1) % roomCapacity;
    if (roomCount < roomCapacity) ++roomCount;
}

uint32_t latestRoomTime() {
    return roomCount ? roomHistory[(roomNext + roomCapacity - 1) % roomCapacity].seconds : 0;
}

void loadRoomHistory() {
    storageReady = LittleFS.begin(false,"/littlefs",3);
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
        if (blank && LittleFS.format()) storageReady = LittleFS.begin(false,"/littlefs",3);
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
    const uint32_t now=time(nullptr);
    const int oldest = first[0].seconds <= first[1].seconds ? 0 : 1;
    for (int i : {oldest, 1 - oldest}) {
        auto file = LittleFS.open(segments[i], FILE_READ);
        if (!file) continue;
        RoomPoint point;
        while (segmentCounts[i] < segmentCapacity &&
               file.read(reinterpret_cast<uint8_t*>(&point), sizeof(point)) == sizeof(point)) {
            ++segmentCounts[i];
            // Preserve physical file order before NTP. A corrupt maximum must
            // not hide good records following it, including after a reboot.
            activeSegment=i;
            if(recording::roomValid(point.seconds,point.temperature,point.humidity,now))
                addRoomPoint(point);
            else roomHistoryFiltered=true;
        }
    }
}

struct RoomFilesGuard {
    RoomFilesGuard(){xSemaphoreTake(roomFilesLock,portMAX_DELAY);}
    ~RoomFilesGuard(){xSemaphoreGive(roomFilesLock);}
};
bool persistRoomPoint(const RoomPoint& point) {
    RoomFilesGuard guard;
    if (!storageReady) return false;
    const int previous = activeSegment;
    const bool rotate = segmentCounts[previous] >= segmentCapacity;
    const int target = rotate ? 1 - previous : previous;
    if(rotate) ++segmentGeneration[target];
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

QueueHandle_t roomUpdates;
uint32_t bootRoomEpoch=0;
void recordRoom() {
    const auto room=govee.latest();
    if(!room.received || room.received==lastStoredPacket)return;
    const int64_t age=esp_timer_get_time()-room.received;
    if(age<0 || age>300000000LL)return;
    const time_t now=time(nullptr);
    const uint32_t seconds=now>=earliestValidTime+age/1000000 ? uint32_t(now-age/1000000) : 0;
    if(!recording::roomDue(room.received,lastStoredPacket,seconds,bootRoomEpoch))return;
    if(!recording::roomValid(seconds?seconds:earliestValidTime,room.temperature,room.humidity,now) ||
       room.battery<0 || room.battery>100)return;
    const uint32_t ms=room.received/1000;
    logCsv(seconds,"govee","room_temperature",room.temperature/100.0,"degC","",ms,roomChannel);
    logCsv(seconds,"govee","room_humidity",room.humidity/100.0,"pct","",ms,roomChannel+1);
    logCsv(seconds,"govee","room_battery",room.battery,"pct","",ms,roomChannel+2);
    lastStoredPacket=room.received;
    if(!seconds)return; // boot-relative CSV until the clock is synchronized
    const RoomPoint point{seconds,static_cast<int16_t>(room.temperature),static_cast<uint16_t>(room.humidity)};
    roomFlashFailed=!persistRoomPoint(point);
    xQueueOverwrite(roomUpdates,&point);
}

// Only the main loop owns the ring. Compact it in place once NTP becomes
// available and again after backwards clock corrections. Never rewrite a file.
void validateRoomCache(){
    static uint32_t checked=0;
    const uint32_t now=time(nullptr);
    if(now<earliestValidTime || (checked && now>=checked && latestRoomTime()<=now)){
        if(now>=earliestValidTime)checked=now;
        return;
    }
    if(recording::filterRoom(roomHistory,roomNext,roomCount,now))roomHistoryFiltered=true;
    checked=now;
}

void sendRoomHistory() {
    char part[768];
    size_t used = snprintf(part, sizeof(part), "{\"clockReady\":%s,\"storageReady\":%s,\"rows\":[",
                           time(nullptr) >= earliestValidTime ? "true" : "false",
                           storageReady ? "true" : "false");
    server.sendHeader("Cache-Control", "no-store");
    const size_t first=(roomNext+roomCapacity-roomCount)%roomCapacity;
    const uint32_t cachedFrom=roomCount?roomHistory[first].seconds:UINT32_MAX;
    size_t counts[2];uint32_t generations[2];int active;
    {
        RoomFilesGuard guard;
        memcpy(counts,segmentCounts,sizeof counts);
        memcpy(generations,segmentGeneration,sizeof generations);
        active=activeSegment;
    }
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200,"application/json","");
    uint32_t previous=0;
    const uint32_t now=time(nullptr);
    auto append=[&](const RoomPoint& point){
        if(!recording::roomValid(point.seconds,point.temperature,point.humidity,now)){
            roomHistoryFiltered=true;return;
        }
        if(point.seconds<=previous)return;
        if(used+48>=sizeof part){server.sendContent(part,used);used=0;esp_task_wdt_reset();}
        used+=snprintf(part+used,sizeof(part)-used,"%s[%lu,%d,%u]",previous?",":"",
                       static_cast<unsigned long>(point.seconds),point.temperature,point.humidity);
        previous=point.seconds;
    };
    for(int segment:{1-active,active}){
        if(server.arg("recent")=="1")break;
        if(!counts[segment])continue;
        File input;
        {RoomFilesGuard guard;input=LittleFS.open(segments[segment],FILE_READ);}
        size_t left=counts[segment];
        while(left && server.client().connected()){
            RoomPoint points[32];const size_t n=std::min(left,size_t(32));
            bool ok;
            {
                RoomFilesGuard guard;
                ok=generations[segment]==segmentGeneration[segment] && input &&
                   input.read(reinterpret_cast<uint8_t*>(points),n*sizeof(RoomPoint))==n*sizeof(RoomPoint);
            }
            // Leave an incomplete response if the source changed during export.
            if(!ok){auto client=server.client();::shutdown(client.fd(),SHUT_RDWR);return;}
            for(size_t i=0;i<n;++i)if(points[i].seconds<cachedFrom)append(points[i]);
            left-=n;
        }
    }
    for(size_t i=0;i<roomCount;++i)append(roomHistory[(first+i)%roomCapacity]);
    server.sendContent(part,used);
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

#include "network_probe.h"
#include "auth.h"
#include "ota_local.h"
#include "operations.h"
#include "control_api.h"
#include "schedule_api.h"
#include "wifi_selection.h"
#include "archive_view.h"

void setup() {
    Serial.begin(115200);
    Serial.println("\nHeizungsmonitor | Hardware-Firmware 2.11.1");
    Serial.printf("Neustartgrund (ESP-IDF): %u\n", unsigned(esp_reset_reason()));
    roomFilesLock=xSemaphoreCreateMutex();
    readingsLock=xSemaphoreCreateMutex();
    diskLock=xSemaphoreCreateRecursiveMutex();
    csvQueue=xQueueCreate(48,sizeof(CsvRecord));
    roomUpdates=xQueueCreate(1,sizeof(RoomPoint));
    if (!roomFilesLock || !readingsLock || !diskLock || !csvQueue || !roomUpdates) {Serial.println("Start: zu wenig RAM"); ESP.restart();}
    prefs.begin("heizmon");
    bootCount=prefs.getUInt("boots",0)+1; prefs.putUInt("boots",bootCount);
    offsets[0]=prefs.getInt("offset4",0); offsets[1]=prefs.getInt("offset27",0);
    oilRateHundredths=prefs.getInt("oil_lph100",0);
    hmota::init();
    authBegin();
    hmota::routes();
    registerAuthRoutes();
    registerOperations();
    registerControlRoutes();
    registerScheduleRoutes();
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
        server.sendHeader("Cache-Control", "no-store");
        server.sendHeader("X-Frame-Options", "DENY");
        server.sendHeader("Referrer-Policy", "no-referrer");
        server.sendHeader("X-Content-Type-Options", "nosniff");
        server.sendHeader("Vary", "Accept-Encoding");
        if (gzip) {
            server.sendHeader("Content-Encoding", "gzip");
            sendBuffer(server, "text/html; charset=utf-8", reinterpret_cast<const char*>(DASHBOARD_GZIP), sizeof(DASHBOARD_GZIP));
        } else {
            sendBuffer(server, "text/html; charset=utf-8", DASHBOARD_SHELL, strlen(DASHBOARD_SHELL));
        }
    });
    server.on("/assets/dashboard",HTTP_GET,[]{
        const String format=server.arg("format");
        if(server.arg("v")!=DASHBOARD_APP_HASH || (format!="gzip"&&format!="raw")){server.send(404,"text/plain","Ansicht wurde aktualisiert. Bitte neu laden.");return;}
        const auto* data=format=="gzip"?DASHBOARD_APP_GZIP:DASHBOARD_APP;
        const size_t size=format=="gzip"?sizeof DASHBOARD_APP_GZIP:sizeof DASHBOARD_APP;
        uint32_t part;
        if(!archive_view::parameter("part",part,0,(size-1)/DASHBOARD_PART_BYTES)){server.send(400,"text/plain","Teil ungueltig");return;}
        const size_t offset=size_t(part)*DASHBOARD_PART_BYTES;
        server.sendHeader("Cache-Control","private, max-age=31536000, immutable");
        server.sendHeader("X-Content-Type-Options","nosniff");
        sendBuffer(server,"application/octet-stream",reinterpret_cast<const char*>(data+offset),std::min(DASHBOARD_PART_BYTES,size-offset));
    });
    server.on("/api/codes/docs",HTTP_GET,[]{
        server.sendHeader("Cache-Control","no-cache");
        if(server.header("Accept-Encoding").indexOf("gzip")>=0){
            server.sendHeader("Content-Encoding","gzip");
            sendBuffer(server,"application/json; charset=utf-8",reinterpret_cast<const char*>(CODING_DOCS_GZIP),sizeof(CODING_DOCS_GZIP));
        }else sendBuffer(server,"application/json; charset=utf-8",CODING_DOCS,strlen(CODING_DOCS));
    });
    server.on("/api/status", HTTP_GET, sendState);
    server.on("/api/room", HTTP_GET, sendRoom);
    server.on("/api/room/history", HTTP_GET, sendRoomHistory);
    server.on("/api/hardware", HTTP_GET, [] { sendHardware(server); });
    server.on("/api/diagnostics", HTTP_GET, [] { sendDiagnostics(server, govee, storageReady); });
    server.on("/api/hardware/history", HTTP_GET, [] { sendHardwareHistory(server); });
    server.on("/api/export", HTTP_GET, [] { exportCsv(server); });
    server.on("/api/sd/days", HTTP_GET, [] { archiveDays(server); });
    registerSdFormatRoutes(server);
    registerSdProbeRoutes(server);
    memcpy(liveMetrics,heatingMetrics,sizeof liveMetrics);
    uartReader.begin();
    initializeHardware();
    loadRoomHistory();
    importRoomHistory();
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    // Keep the default modem sleep: this SDK's NimBLE coexistence requires it.
    // Restore the pre-update association policy for the controlled regression
    // comparison. A stronger RSSI alone did not establish a working LAN path.
    WiFi.setScanMethod(WIFI_FAST_SCAN);
    WiFi.onEvent([](WiFiEvent_t, WiFiEventInfo_t info){wifiLastReason=info.wifi_sta_disconnected.reason;++wifiLosses;wifiSocketReset=true;}, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
    WiFi.setAutoReconnect(true);
    WiFi.setHostname("heizungsmonitor");
    if (localWifi.ssid[0]) WiFi.begin(localWifi.ssid, localWifi.pass);
    lastAttempt = millis();
    configTime(0, 0, "pool.ntp.org", "time.cloudflare.com");
    Serial.println(localWifi.ssid[0] ? "WLAN-Verbindung gestartet." : "Offlinebetrieb ohne WLAN-Zugangsdaten.");
    Serial.printf("Freier Heap nach Hardware-Start: %u Bytes\n", ESP.getFreeHeap());
    bootRoomEpoch=latestRoomTime();
    pendingStartupSdProbe=expectSdCard && !sdReady;
    esp_task_wdt_init(30,true);
    esp_task_wdt_add(nullptr);
    if (xTaskCreate(collectTask,"messungen",4096,nullptr,2,nullptr)!=pdPASS ||
        xTaskCreate(writeTask,"sd-writer",4096,nullptr,1,nullptr)!=pdPASS) ESP.restart();
    if(xTaskCreatePinnedToCore([](void*){
        // Use the pre-update BLE initialization order for this comparison.
        Serial.println(govee.begin() ? "Bluetooth-Scan gestartet." : "Bluetooth-Scan fehlgeschlagen.");
        bleStartFinished=true;
        for(;;){
            const uint32_t recovery=wifiRecoveryStarted.load();
            govee.tick(recovery&&uint32_t(millis()-recovery)<12000);
            vTaskDelay(pdMS_TO_TICKS(500));
        }
    },"govee-scan",6144,nullptr,1,nullptr,0)!=pdPASS) {
        bleStartFinished=true;
        noteEvent("BLE-Start: zu wenig RAM","ble_start_failed",1);
    }
    archive_view::begin();
}

void loop() {
    chipTemperature.tick(millis(),[]{return temperatureRead();});
    authTick();
    hmota::tick();
    tickStationAnnouncement();
    tickGatewayProbe(hmota::active||hmota::restartAt);
    tickTcpSnapshot();
    if(packing)packTick();else csvTransfer.tick();
    archive_view::tick();
    if(!hmota::active)prepareYesterday();
    const uint32_t loopAt = millis();
    if (lastLoopAt) maxLoopPauseMs = std::max(maxLoopPauseMs, uint32_t(loopAt - lastLoopAt));
    lastLoopAt = loopAt;
    if(pendingStartupSdProbe && bleStartFinished && loopAt>=10000){
        pendingStartupSdProbe=false;
        if(!sdReady && !sdMaintenance)sdRecoverStartup=beginSdProbe();
    }
    if(sdFormatResult.load() || sdProbeDone.load()){ DiskGuard guard; finishSdFormat(); finishSdProbe(); }
    refreshView();
    static bool priorSd=true, priorKw=true;
    const bool logHealthy=sdReady && !(lastSdFailure && lastSdFailure>=lastSdSuccess);
    if (!sdMaintenance && priorSd!=logHealthy){noteEvent(logHealthy?"SD wieder bereit":"SD nicht bereit / Schreibfehler","sd_ready",logHealthy);priorSd=logHealthy;}
    const bool kwHealthy=heating.lastResponse && millis()-heating.lastResponse<180000;
    if(millis()>180000 && priorKw!=kwHealthy){noteEvent(kwHealthy?"KW antwortet":"KW ohne aktuelle Antwort","kw_responding",kwHealthy);priorKw=kwHealthy;}
    RoomPoint point;
    if(xQueueReceive(roomUpdates,&point,0)==pdTRUE) addRoomPoint(point);
    validateRoomCache();
    collectHardwareHistory();
    if (localWifi.ssid[0]) {
        static bool reconnectWaiting=false;
        static uint32_t reconnectAt=0;
        static uint8_t priorAp[6]{};
        static bool scanning=false,havePriorAp=false;
        static unsigned retries=0;
        const bool hasAddress=WiFi.status()==WL_CONNECTED && uint32_t(WiFi.localIP())!=0;
        if(hasAddress && !reconnectWaiting){
            wifiRecoveryStarted=0;
            lastAttempt=millis();retries=0;
            if(!online || !havePriorAp || wifiSocketReset.load()){
                const auto* ap=WiFi.BSSID();
                if(ap){memcpy(priorAp,ap,6);havePriorAp=true;}
            }
        }
        // Recreate the station after DHCP stalls. Do not retry merely because
        // BLE or the archive is still initializing. Keep sampling throughout.
        const uint32_t retryDelay=15000UL << std::min(retries,2u);
        if(!hasAddress && !reconnectWaiting && millis()-lastAttempt>=retryDelay &&
           !sdMaintenance && !sdExporting && !gatewayProbe){
            if(retries<3)++retries;
            Serial.println("HM-NET: no address, restarting station");
            usbReconnectRequested=true;
        }
        if(usbReconnectRequested && !gatewayProbe && !stationAnnouncePending && !reconnectWaiting){
            usbReconnectRequested=false;
            wifiRecoveryStarted=millis();
            realtime.close();auto client=server.client();closeIncompleteClient(client);server.stop();online=false;
            WiFi.setAutoReconnect(false);WiFi.disconnect(false,false);
            WiFi.mode(WIFI_OFF);
            reconnectWaiting=true;reconnectAt=millis();
        }
        const uint32_t elapsedReconnect=millis()-reconnectAt;
        if(reconnectWaiting&&!scanning&&elapsedReconnect>=1000){
            WiFi.mode(WIFI_STA);
            WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
            WiFi.setHostname("heizungsmonitor");
            if(havePriorAp&&retries==1)
                scanning=WiFi.scanNetworks(true,false,false,300,0,localWifi.ssid)==WIFI_SCAN_RUNNING;
        }
        if(reconnectWaiting&&elapsedReconnect>=1000&&
           (!scanning||WiFi.scanComplete()!=WIFI_SCAN_RUNNING||millis()-reconnectAt>10000)){
            uint8_t target[6]{};
            int channel=0,best=-70;
            if(scanning){
                int count=WiFi.scanComplete();
                if(count<0)esp_wifi_scan_stop();
                for(int i=0;i<count;++i){
                    const auto* ap=WiFi.BSSID(i);
                    auto mode=WiFi.encryptionType(i);
                    if(!ap||!memcmp(ap,priorAp,6)||WiFi.SSID(i)!=localWifi.ssid||
                       (mode!=WIFI_AUTH_WPA2_PSK&&mode!=WIFI_AUTH_WPA2_WPA3_PSK&&mode!=WIFI_AUTH_WPA3_PSK)||
                       WiFi.RSSI(i)<=best)continue;
                    best=WiFi.RSSI(i);channel=WiFi.channel(i);memcpy(target,ap,6);
                }
                WiFi.scanDelete();scanning=false;
            }
            if(channel)havePriorAp=false;
            if(channel)Serial.printf("HM-NET: alternative AP channel=%d RSSI=%d\n",channel,best);
            WiFi.begin(localWifi.ssid,localWifi.pass,channel,channel?target:nullptr);WiFi.setAutoReconnect(true);
            lastAttempt=millis();reconnectWaiting=false;Serial.println("HM-NET RECONNECT STARTED");
        }
        // Use the SDK reconnect path; no proactive AP handover by RSSI.
        // A fast disconnect/reconnect can finish between two loop iterations.
        // Recreate listeners even if the sampled Wi-Fi status stayed connected.
        if(wifiSocketReset.exchange(false)&&online){
            realtime.close();auto client=server.client();closeIncompleteClient(client);server.stop();online=false;
        }
        const bool connected = !reconnectWaiting && bleStartFinished && archive_view::initialized && WiFi.status() == WL_CONNECTED && uint32_t(WiFi.localIP())!=0;
        if (connected && !online) {
            noteEvent("WLAN verbunden","wifi_connected",1);
            usbAnnounceRequested=true;
            server.begin();
            beginRealtime();
            Serial.print("Dashboard: http://");
            Serial.println(WiFi.localIP());
        } else if (!connected && online) {
            noteEvent("WLAN getrennt","wifi_connected",0);
            realtime.close();
            server.stop();
            Serial.println("WLAN getrennt.");
        }
        online = connected;
        if (online) {
            const auto latest = roomCount ? roomHistory[(roomNext + roomCapacity - 1) % roomCapacity] : RoomPoint{};
            tickRealtime(govee, storageReady, roomCount ? latest.seconds : 0, latest.temperature, latest.humidity);
            server.handleClient();
        }
    }
    if (millis() - lastConsoleStatusAt >= 15000) {
        lastConsoleStatusAt = millis();
        Serial.printf("System: uptime=%llu s, heap=%u, block=%u ram8=%u block8=%u minHeap=%u wifi=%d, maxLoop=%lu ms, sendAborts=%lu\n",
            (unsigned long long)(esp_timer_get_time() / 1000000ULL), ESP.getFreeHeap(), ESP.getMaxAllocHeap(),
            heap_caps_get_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),ESP.getMinFreeHeap(),int(WiFi.status()),
            (unsigned long)maxLoopPauseMs, (unsigned long)networkWriteAborts);
        Serial.printf("Logger: SD=%d Govee=%lu Fühler=%lu KW=%lu Queue=%u Fehler=%lu Erfassung=%lu ms SD-Task=%lu ms\n",
            int(sdReady.load()),(unsigned long)writes[0].ok.load(),(unsigned long)writes[1].ok.load(),(unsigned long)writes[2].ok.load(),
            (unsigned)uxQueueMessagesWaiting(csvQueue),(unsigned long)sdErrors.load(),(unsigned long)(millis()-collectorBeat.load()),(unsigned long)(millis()-writerBeat.load()));
        Serial.printf("Netzwerk: IP=%s Kanal=%ld RSSI=%ld dBm AP=%s Gateway=%s Maske=%s letzterAbbruch=%u\n",WiFi.localIP().toString().c_str(),(long)WiFi.channel(),(long)WiFi.RSSI(),
            WiFi.BSSIDstr().c_str(),WiFi.gatewayIP().toString().c_str(),WiFi.subnetMask().toString().c_str(),wifiLastReason.load());
        Serial.printf("SD-Index: Tag=%lu Bytes=%lu/%lu Fehler-Tag=%lu\n",(unsigned long)archive_view::activeDay.load(),
            (unsigned long)archive_view::progress.load(),(unsigned long)archive_view::target.load(),(unsigned long)archive_view::failedDay.load());
    }
    esp_task_wdt_reset();
    delay(sdExporting?1:2);
}
