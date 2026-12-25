#pragma once
#include <esp_attr.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <SD.h>
#include <SPI.h>
#include <time.h>
#include <atomic>
#include "heating.h"
#include "recording_health.h"

struct ProbeReading {
    int gpio;
    unsigned count = 0;
    bool valid = false;
    float value = NAN, raw = NAN;
    int offsetTenths = 0;
    uint32_t receivedAt = 0, readAttempts = 0;
};
extern SemaphoreHandle_t diskLock;
struct DiskGuard { DiskGuard(){xSemaphoreTakeRecursive(diskLock,portMAX_DELAY);} ~DiskGuard(){xSemaphoreGiveRecursive(diskLock);} };
// Directory names do not require opening/stat-ing every unrelated log file.
String nextLogName(File& directory){
    const String path=directory.getNextFileName();
    return path.substring(path.lastIndexOf('/')+1);
}
class TemperatureProbe : public ProbeReading {
public:
    explicit TemperatureProbe(int pin) : ProbeReading{pin}, bus(pin), sensor(&bus) {}

    void begin() {
        sensor.begin();
        count = sensor.getDeviceCount();
        valid = false;
        if (count == 1 && sensor.getAddress(address, 0) && address[0] == 0x28) {
            sensor.setResolution(address, 12);
            sensor.setWaitForConversion(false);
            sensor.setCheckForConversion(false);
            sensor.requestTemperatures();
            converting = true;
        } else {
            converting = false;
        }
        requestedAt = millis();
        Serial.printf("DS18B20 GPIO%d: %u Fühler gefunden\n", gpio, count);
    }

    void tick(int correction) {
        const uint32_t now = millis();
        if (converting && now - requestedAt >= 800) {
            const float measured = sensor.getTempC(address);
            ++readAttempts;
            valid = measured != DEVICE_DISCONNECTED_C && measured >= -55 && measured <= 125;
            if (valid) {
                offsetTenths = correction;
                raw = measured;
                value = measured + offsetTenths / 10.0f;
                receivedAt = now;
            }
            converting = false;
        } else if (!converting && now - requestedAt >= (valid ? 10000UL : 30000UL)) {
            if (!valid) begin();
            else {
                sensor.requestTemperatures();
                requestedAt = now;
                converting = true;
            }
        }
    }

private:
    OneWire bus;
    DallasTemperature sensor;
    DeviceAddress address{};
    bool converting = false;
    uint32_t requestedAt = 0;
};

struct HardwarePoint {
    uint32_t timestamp;
    float value;
    uint16_t metric;
};

constexpr size_t hardwareHistoryCapacity = 512;
// This target maps .rtc_noinit to RTC slow RAM. Only entries written since
// this boot are valid: keep both ring indices and counts in ordinary BSS.
RTC_NOINIT_ATTR HardwarePoint hardwareHistory[hardwareHistoryCapacity];
size_t hardwareHistoryCount = 0, hardwareHistoryNext = 0;
uint32_t hardwareSequence = 0;
uint32_t hardwareRecorded[heatingMetricCount + 2]{};
uint32_t hardwareLogged[heatingMetricCount + 2]{};
std::atomic<bool> sdReady{false};
std::atomic<bool> sdMaintenance{false};
std::atomic<bool> archiveIndexBusy{false};
std::atomic<bool> archiveManifestDirty{true};
std::atomic<uint32_t> sdErrors{0}, lastSdFailure{0};
std::atomic<uint32_t> lastSdSuccess{0};
std::atomic<bool> sdStartupTestPassed{false};

HeatingStatus heating;
uint8_t hardwareProfileMask=0;
TemperatureProbe sensor1(temperaturePin1), sensor2(temperaturePin2);
ProbeReading probe1{temperaturePin1}, probe2{temperaturePin2};

uint32_t sampleTimestamp(uint32_t receivedAt) {
    const time_t now = time(nullptr);
    if (now < 1704067200) return 0;
    return static_cast<uint32_t>(now - (millis() - receivedAt) / 1000);
}

#include "io_metrics.h"
void mountSdCard(bool writeTest = true,bool qualify=false) {
    const bool previousTest = sdStartupTestPassed;
    sdStartupTestPassed = false;
    for(uint32_t frequency : {1000000u,400000u}) {
        if(SD.begin(sdCsPin,SPI,frequency,"/sd",6,false) && SD.cardType()!=CARD_NONE){
            io.hz=frequency;sdReady=true;
            break;
        }
        sdReady=false;
        SD.end();
        digitalWrite(sdCsPin,HIGH);
        delay(200);
    }
    if(qualify&&sdReady)qualifyCard();
    if(sdReady)archiveManifestDirty=true;
    if (!writeTest) {
        sdStartupTestPassed = sdReady && previousTest;
        return;
    }
    if (sdReady && !SD.exists("/logs")) sdReady = SD.mkdir("/logs");
    if (sdReady) {
        char path[48];
        snprintf(path,sizeof(path),"/logs/.check-%08lx.tmp",(unsigned long)esp_random());
        if (SD.exists(path)) return;
        const char marker[] = "ESP32-SD-CHECK";
        char readback[sizeof(marker)]{};
        auto test = SD.open(path, FILE_WRITE);
        const bool written = test && test.write(reinterpret_cast<const uint8_t*>(marker), sizeof(marker)) == sizeof(marker);
        test.close();
        test = SD.open(path, FILE_READ);
        sdStartupTestPassed = written && test &&
            test.read(reinterpret_cast<uint8_t*>(readback), sizeof(readback)) == sizeof(readback) &&
            memcmp(marker, readback, sizeof(marker)) == 0;
        test.close();
        if (!SD.remove(path)) sdStartupTestPassed = false;
    }
    if(qualify && !sdStartupTestPassed && io.hz>1000000){
        SD.end();sdReady=false;++io.errors;io.hz=0;
        mountSdCard(true,false);
        return;
    }
    Serial.println(sdReady ? "microSD: bereit." : "microSD: nicht verfügbar. Karte und Verdrahtung prüfen.");
}

void initializeHardware() {

    sensor1.begin();
    sensor2.begin();
    SPI.begin(sdClockPin, sdMisoPin, sdMosiPin, sdCsPin);
    pinMode(sdCsPin,OUTPUT);
    digitalWrite(sdCsPin,HIGH);
    delay(550);
    mountSdCard(true,true);
    if(!sdReady){
        delay(700);
        SPI.begin(sdClockPin,sdMisoPin,sdMosiPin,sdCsPin);
        mountSdCard(true,true);
    }
}

void addHardwarePoint(uint16_t metric, uint32_t receivedAt, float value, uint32_t interval) {
    if (!receivedAt || receivedAt == hardwareRecorded[metric]) return;
    const uint32_t timestamp = sampleTimestamp(receivedAt);
    if (!timestamp) return;
    if (hardwareRecorded[metric] && receivedAt - hardwareRecorded[metric] < interval) return;
    hardwareHistory[hardwareHistoryNext] = {timestamp, value, metric};
    hardwareHistoryNext = (hardwareHistoryNext + 1) % hardwareHistoryCapacity;
    if (hardwareHistoryCount < hardwareHistoryCapacity) ++hardwareHistoryCount;
    hardwareRecorded[metric] = receivedAt;
    ++hardwareSequence;
}

void collectHardwareHistory() {
    for (size_t i = 0; i < heatingMetricCount; ++i) {
        const auto& metric = heatingMetrics[i];
        if(unusedA1(metric.address))continue;
        if (metric.fresh(millis())) addHardwarePoint(i, metric.receivedAt, metric.value, 0);
    }
    if (probe1.valid) addHardwarePoint(heatingMetricCount, probe1.receivedAt, probe1.value, 60000);
    if (probe2.valid) addHardwarePoint(heatingMetricCount + 1, probe2.receivedAt, probe2.value, 60000);
}

// One CSV per UTC day. Raw read timestamps remain attached to every row.
extern uint32_t bootCount;
std::atomic<int> oilRateHundredths{0};
bool adminAuthorized(WebServer& web);
bool writeCsv(uint32_t timestamp, const char* source, const char* metric, float value, const char* unit, const char* context,bool relative) {
    if (sdMaintenance || !sdReady || (lastSdFailure && millis() - lastSdFailure < 30000)) return false;
    const time_t epoch = timestamp;
    tm date{};
    gmtime_r(&epoch, &date);
    char path[32], stamp[24], line[192];
    strftime(path, sizeof(path), "/logs/%Y-%m-%d.csv", &date);
    strftime(stamp, sizeof(stamp), "%Y-%m-%dT%H:%M:%SZ", &date);
    if(relative) {
        snprintf(path,sizeof(path),"/logs/boot-%lu.csv",(unsigned long)bootCount);
        snprintf(stamp,sizeof(stamp),"%lu",(unsigned long)timestamp);
    }
    const uint32_t writeStart=micros();
    auto file = SD.open(path, FILE_APPEND);
    bool ok = bool(file);
    if (ok && file.size() == 0) {
        archiveManifestDirty=true;
        const char* header = relative ? "uptime_s,source,metric,value,unit\n" : "timestamp_utc,source,metric,value,unit\n";
        ok = file.print(header) == strlen(header);
    }
    int length = snprintf(line, sizeof(line), "%s,%s,%s,%.4f,%s\n",
                                stamp, source, metric, value, unit);
    if (context && *context) {
        if(!strcmp(source,"optolink"))
            length+=snprintf(line+length,sizeof(line)-length,"%s,monitor,burner_rate_lph,%s,l/h\n",stamp,context);
        else length+=snprintf(line+length,sizeof(line)-length,"%s,calibration,%s_offset,%s,K\n",stamp,metric,context);
    }
    if (ok) ok = file.write(reinterpret_cast<const uint8_t*>(line), length) == size_t(length);
    file.close();
    if (!ok) {
        lastSdFailure = millis();
        ++sdErrors;
        Serial.println("microSD: Schreibfehler. Erneuter Versuch in 30 Sekunden.");
    } else {
        io.lastWriteUs=micros()-writeStart;io.writeUs+=io.lastWriteUs.load();io.writeBytes+=length;
        lastSdSuccess = millis();
    }
    return ok;
}

struct CsvRecord {
    uint32_t stamp;
    const char* source;
    char key[24];
    float value;
    const char* unit;
    char offset[10];
    bool relative;
    uint8_t channel; // use the padding byte, no extra queue allocation
};
static_assert(sizeof(CsvRecord)==52,"CSV queue RAM budget");
constexpr uint8_t roomChannel=heatingMetricCount+2, channelCount=roomChannel+3;
std::atomic<uint32_t> recordingAck[channelCount]{};
std::atomic<bool> roomFlashFailed{false},roomHistoryFiltered{false};
QueueHandle_t csvQueue;
struct WriteStats { std::atomic<uint32_t> ok{0}, failed{0}, last{0}, dropped{0}; };
WriteStats writes[4];
int sourceIndex(const char* source) {
    if(!strcmp(source,"govee"))return 0;
    if(!strcmp(source,"ds18b20") || !strcmp(source,"calibration_event"))return 1;
    return !strcmp(source,"optolink") ? 2 : 3;
}
bool logCsv(uint32_t stamp,const char* source,const char* key,float value,const char* unit,const char* offset="",uint32_t sampleMs=0,uint8_t channel=255) {
    if (!isfinite(value)) return false;
    CsvRecord row{stamp?stamp:sampleMs/1000,source,{},value,unit,{},stamp==0,channel};
    strlcpy(row.key,key,sizeof(row.key));
    strlcpy(row.offset,offset,sizeof(row.offset));
    if (csvQueue && xQueueSend(csvQueue,&row,0)==pdTRUE) return true;
    ++writes[sourceIndex(source)].dropped;
    return true; // Account for this sample once when the bounded buffer is full.
}
void logHardware(HeatingMetric* metrics, ProbeReading& first, ProbeReading& second) {

    for (size_t i = 0; i < heatingMetricCount; ++i) {
        const auto& metric = metrics[i];
        if(unusedA1(metric.address))continue;
        if (!metric.fresh(millis()) || metric.receivedAt == hardwareLogged[i] || !recording::plausible(metric.value,metric.minimum,metric.maximum)) continue;
        char key[12];
        snprintf(key, sizeof(key), "0x%04X", metric.address);
        char context[10]={};
        const int rate=oilRateHundredths;
        if(metric.address==0x08A7 && rate>0)snprintf(context,sizeof context,"%.2f",rate/100.0);
        if (logCsv(sampleTimestamp(metric.receivedAt), "optolink", key, metric.value, metric.unit,context,metric.receivedAt,i)) {
            hardwareLogged[i] = metric.receivedAt;
        }
    }
    ProbeReading* probes[] = {&first, &second};
    for (size_t i = 0; i < 2; ++i) {
        const auto& probe = *probes[i];
        const size_t id = heatingMetricCount + i;
        if (!probe.valid || !recording::plausible(probe.raw,-55,125) || !recording::plausible(probe.value,-75,145) || (hardwareLogged[id] && probe.receivedAt - hardwareLogged[id] < 60000)) continue;
        const char* key = i == 0 ? "probe_gpio4" : "probe_gpio27";
        char offset[10];
        snprintf(offset,sizeof(offset),"%.1f", probe.offsetTenths/10.0);
        if (logCsv(sampleTimestamp(probe.receivedAt), "ds18b20", key, probe.value, "degC",offset,probe.receivedAt,id)) {
            hardwareLogged[id] = probe.receivedAt;
        }
    }
}

void sendBuffer(WebServer& web, const char* contentType, const char* content, size_t length) {
    web.setContentLength(length);
    web.send(200, contentType, "");
    auto client = web.client();
    size_t sent = 0;
    const uint32_t startedAt = millis();
    // Drop a stalled transfer so the next dashboard request can be served.
    while (sent < length && client.connected() && millis() - startedAt < 5000) {
        const size_t remaining = length - sent;
        const size_t chunk = remaining < 512 ? remaining : 512;
        const size_t written = boundedTcpWrite(client, reinterpret_cast<const uint8_t*>(content + sent), chunk, httpWriteTimeoutMs);
        sent += written;
        if (written != chunk) break;
        delay(1);
    }
    if (sent < length) {
        // WebServer::client() is a shared copy; stop() alone on that copy can
        // leave the original socket alive after sending an incomplete body.
        closeIncompleteClient(client);
    }
}

void sendHardware(WebServer& web) {
    // Two passes over the immutable web snapshot avoid a large contiguous heap allocation.
    size_t length=0;
    const uint32_t snapshotAt=millis();
    const bool cardReady=sdReady.load();
    const unsigned long errors=sdErrors.load();
    char block[1024];
    size_t used=0;
    for (unsigned pass=0; pass<2; ++pass) {
        auto emit=[&](const char* text) {
            size_t n=strlen(text);
            if(!pass){length+=n;return;}
            if(used+n>sizeof block){web.sendContent(block,used);used=0;}
            memcpy(block+used,text,n);used+=n;
        };
        char part[384];
        snprintf(part, sizeof(part), "{\"optolink\":{\"syncs\":%lu,\"responses\":%lu,\"timeouts\":%lu,"
                 "\"rejected\":%lu,\"profile_known\":%s},\"sd\":{\"ready\":%s,\"errors\":%lu},\"fields\":[",
                 static_cast<unsigned long>(heating.syncs), static_cast<unsigned long>(heating.responses),
                 static_cast<unsigned long>(heating.timeouts), static_cast<unsigned long>(heating.rejected), hardwareProfileMask ? "true" : "false",
                 cardReady ? "true" : "false", errors);
        emit(part);
        for (size_t i = 0; i < heatingMetricCount; ++i) {
            const auto& metric = heatingMetrics[i];
            if(unusedA1(metric.address))continue;
            if(hardwareProfileMask && !(metric.profiles&hardwareProfileMask))continue;
            char value[40] = "null";
            if (metric.fresh(snapshotAt))
                snprintf(value, sizeof(value), "%.4f", metric.value);
            snprintf(part, sizeof(part), "%s{\"id\":%u,\"name\":\"%s\",\"unit\":\"%s\","
                     "\"address\":\"0x%04X\",\"binary\":%s,\"interval\":%lu,\"value\":%s,\"state\":\"%s\",\"age\":%ld}",
                     i ? "," : "", unsigned(i), metric.name, metric.unit, metric.address,
                     metric.binary() ? "true" : "false", (unsigned long)(metric.interval/1000), value,
                     metric.fresh(snapshotAt) ? "current" : !metric.attempted ? "unread" : metric.receivedAt ? "stale" : "communication_error",
                     metric.receivedAt ? static_cast<long>((snapshotAt - metric.receivedAt) / 1000) : -1L);
            emit(part);
        }
        ProbeReading* probes[] = {&probe1, &probe2};
        for (size_t i = 0; i < 2; ++i) {
            const auto& probe = *probes[i];
            char value[32] = "null";
            if (probe.valid) snprintf(value, sizeof(value), "%.4f", probe.value);
            snprintf(part, sizeof(part), ",{\"id\":%u,\"name\":\"%s\",\"unit\":\"°C\","
                     "\"address\":\"GPIO%d\",\"binary\":false,\"value\":%s,\"age\":%ld,\"devices\":%u}",
                     unsigned(heatingMetricCount + i), i == 0 ? temperatureName1 : temperatureName2, probe.gpio, value,
                     probe.receivedAt ? static_cast<long>((snapshotAt - probe.receivedAt) / 1000) : -1L, probe.count);
            emit(part);
        }
        emit("]}");
        if (!pass) {
            web.sendHeader("Cache-Control","no-store");
            web.setContentLength(length);
            web.send(200,"application/json; charset=utf-8","");
        }
    }
    if(used)web.sendContent(block,used);
}

void sendHardwareHistory(WebServer& web) {
    web.sendHeader("Cache-Control", "no-store");
    size_t contentLength = 11; // {"rows":[ + ]}
    for (size_t i = 0; i < hardwareHistoryCount; ++i) {
        const auto& point = hardwareHistory[(hardwareHistoryNext + hardwareHistoryCapacity - hardwareHistoryCount + i)
                                           % hardwareHistoryCapacity];
        contentLength += snprintf(nullptr, 0, "%s[%lu,%u,%.4f]", i ? "," : "",
            (unsigned long)point.timestamp, unsigned(point.metric), point.value);
    }
    web.setContentLength(contentLength);
    web.send(200, "application/json", "");
    char part[768] = "{\"rows\":[";
    size_t used = strlen(part);
    for (size_t i = 0; i < hardwareHistoryCount && web.client().connected(); ++i) {
        const auto& point = hardwareHistory[(hardwareHistoryNext + hardwareHistoryCapacity - hardwareHistoryCount + i)
                                           % hardwareHistoryCapacity];
        if (used + 64 >= sizeof(part)) {
            web.sendContent(part, used);
            used = 0;
        }
        used += snprintf(part + used, sizeof(part) - used, "%s[%lu,%u,%.4f]", i ? "," : "",
                         static_cast<unsigned long>(point.timestamp), unsigned(point.metric), point.value);
    }
    web.sendContent(part, used);
    web.sendContent("]}");
}

std::atomic<bool> sdExporting{false};
// The browser asks for at most one month of file sizes, then fetches small slices.
// Each request finishes before another dashboard action needs the HTTP server.
bool knownDaySize(uint32_t,uint32_t&);
void archiveDays(WebServer& web) {
    const String first=web.arg("first"), days=web.arg("days");
    const unsigned long epoch=strtoul(first.c_str(),nullptr,10);
    const int count=days.toInt();
    if(String(epoch)!=first || epoch<1704067200UL || epoch>4102444800UL ||
       epoch%86400 || count<1 || count>31 || String(count)!=days){
        web.send(400,"text/plain","Zeitraum ungueltig");return;
    }
    String json="[";
    for(int i=0;i<count;++i){
        uint32_t bytes=0;
        if(!sdReady||sdMaintenance){web.send(503,"text/plain","SD nicht bereit");return;}
        if(!knownDaySize(epoch+i*86400UL,bytes)){
            time_t t=epoch+i*86400UL;
            tm utc{};gmtime_r(&t,&utc);
            char path[32];strftime(path,sizeof path,"/logs/%Y-%m-%d.csv",&utc);
            DiskGuard guard;auto file=ioOpen(path);if(file)bytes=file.size();
        }
        if(bytes){if(json.length()>1)json+=',';json+="["+String(epoch+i*86400UL)+","+String(bytes)+"]";}
    }
    web.sendHeader("Cache-Control","no-store");
    web.send(200,"application/json",json+"]");
}
// SDK WiFiClient copies share the socket. Keep just one response in flight,
// advance at most one block per loop, and never wait for the TCP send window.
#include "pack_job.h"
struct CsvTransfer {
    File file;WiFiClient client;
    std::unique_ptr<uint8_t[]> buffer;
    size_t left=0,used=0,at=0,capacity=0;
    uint32_t last=0;
    wifi_power_t previousPower=WIFI_POWER_13dBm;
    bool limited=false;
    void finish(bool error){
        if(limited){WiFi.setTxPower(previousPower);limited=false;}
        if(error){++io.errors;closeIncompleteClient(client);}else client.stop();
        {DiskGuard guard;file.close();sdExporting=false;}
        buffer.reset();io.active=0;left=used=at=0;
    }
    void tick(){
        if(!sdExporting)return;
        if(!sdReady||sdMaintenance||client.fd()<0||uint32_t(millis()-last)>8000){finish(true);return;}
        if(at==used){
            if(!left){finish(false);return;}
            size_t n=std::min(left,capacity);
            {DiskGuard lock;used=ioRead(file,buffer.get(),n);}
            if(used!=n){finish(true);return;}
            left-=used;at=0;
        }
        int n=::send(client.fd(),buffer.get()+at,used-at,MSG_DONTWAIT);
        if(n>0){at+=n;last=millis();io.sent+=n;if(!left&&at==used)finish(false);}
        else if(n==0||(errno!=EAGAIN&&errno!=EWOULDBLOCK&&errno!=EINTR))finish(true);
    }
} csvTransfer;
void exportCsv(WebServer& web) {
    const bool packed=web.arg("packed")=="1";
    if(packing&&packed&&web.arg("date")==packing->date){
        web.send(202,"application/json",String("{\"percent\":")+uint32_t(100ULL*packing->read/packing->size)+"}");
        return;
    }
    if(sdExporting){web.sendHeader("Retry-After","1");web.send(503,"text/plain","Download aktiv");return;}
    const String date = web.arg("date");
    bool valid = date.length() == 10;
    for (unsigned i = 0; valid && i < date.length(); ++i) {
        valid = i == 4 || i == 7 ? date[i] == '-' : isDigit(date[i]);
    }
    const String boot=web.arg("boot");
    const bool relative=boot.length() && boot.length()<=10 && boot.toInt()>0 && String(boot.toInt())==boot;
    if (!valid && !relative) {
        web.send(400, "text/plain; charset=utf-8", "Datum als JJJJ-MM-TT angeben.");
        return;
    }
    if (sdMaintenance || !sdReady) {
        web.send(503, "text/plain; charset=utf-8", "microSD ist nicht verfügbar.");
        return;
    }
    const String stem=relative?"boot-"+boot:date;
    File file;
    size_t left=0;
    if(packed){
        if(!valid||relative||web.hasArg("offset")||web.hasHeader("Range")){web.send(400,"text/plain","P1");return;}
        const auto result=packedFile(date,file,left,false,web.arg("cached")=="1");
        if(result==PackState::Started){web.send(202,"application/json","{\"percent\":0}");return;}
        if(result==PackState::Busy){web.send(503,"text/plain","Archiv belegt");return;}
        if(result!=PackState::Ready){web.send(409,"text/plain","Original verwenden");return;}
    }else{
        {DiskGuard guard;if(sdReady&&!sdMaintenance)file=ioOpen("/logs/"+stem+".csv");if(file)left=file.size();}
        if(!file){web.send(404,"text/plain; charset=utf-8","Für diesen UTC-Tag liegt keine CSV-Datei vor.");return;}
    }
    const size_t total=left;
    uint32_t offset=0;
    const bool ranged=web.hasHeader("Range")&&!web.hasHeader("If-Range");
    if(web.hasArg("offset")){
        const String pos=web.arg("offset"),len=web.arg("bytes");
        offset=strtoul(pos.c_str(),nullptr,10);const int n=len.toInt();
        if(ranged||pos!=String(offset)||len!=String(n)||n<1||n>131072){
            web.send(400,"text/plain","Ungueltiger Dateiausschnitt");return;
        }
        if(offset>=total){web.send(416,"text/plain","Dateigroesse geaendert");return;}
        left=std::min(total-offset,size_t(n));
    }else if(ranged){
        ByteRange r{};
        if(!parseByteRange(web.header("Range").c_str(),total,r)){
            web.sendHeader("Content-Range","bytes */"+String(total));web.send(416,"text/plain","Range");return;
        }
        offset=r.first;left=r.length;
    }
    if(offset){DiskGuard guard;if(!ioSeek(file,offset)){web.send(503,"text/plain","Lesefehler");return;}}
    // Tiny boot logs and fragmented heaps should not require a contiguous 4 KiB.
    size_t capacity=std::min(left,size_t(4096));
    while(capacity){
        csvTransfer.buffer.reset(new(std::nothrow) uint8_t[capacity]);
        if(csvTransfer.buffer)break;
        if(capacity<=512){
            web.sendHeader("Retry-After","2");
            web.send(503,"text/plain","Zu wenig RAM fuer Download");return;
        }
        capacity=std::max(size_t(512),capacity/2);
    }
    csvTransfer.capacity=capacity;
    if(!packed&&!web.hasArg("offset"))web.sendHeader("Content-Disposition","attachment; filename=heizung-"+stem+".csv");
    web.sendHeader("Cache-Control","no-store");web.sendHeader("Accept-Ranges","bytes");
    if(ranged)web.sendHeader("Content-Range","bytes "+String(offset)+"-"+String(offset+left-1)+"/"+String(total));
    web.setContentLength(left);web.send(ranged?206:200,packed?"application/octet-stream":"text/csv; charset=utf-8","");
    // A brownout occurred during a long transfer. Limit only strong-link
    // bursts and restore the original WiFi setting on every exit.
    if(left>=65536 && WiFi.RSSI()>-60 && WiFi.RSSI()<0){
        csvTransfer.previousPower=WiFi.getTxPower();
        if(csvTransfer.previousPower>WIFI_POWER_13dBm)csvTransfer.limited=WiFi.setTxPower(WIFI_POWER_13dBm);
    }
    csvTransfer.file=file;csvTransfer.client=web.client();csvTransfer.left=left;
    csvTransfer.last=millis();io.active=1;sdExporting=true;
}
