#pragma once
#include <OneWire.h>
#include <DallasTemperature.h>
#include <SD.h>
#include <SPI.h>
#include <time.h>
#include <atomic>
#include "heating.h"

class TemperatureProbe {
public:
    explicit TemperatureProbe(int pin) : gpio(pin), bus(pin), sensor(&bus) {}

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

    void tick() {
        const uint32_t now = millis();
        if (converting && now - requestedAt >= 800) {
            const float measured = sensor.getTempC(address);
            ++readAttempts;
            valid = measured != DEVICE_DISCONNECTED_C && measured >= -55 && measured <= 125;
            if (valid) {
                value = measured;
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

    int gpio;
    unsigned count = 0;
    bool valid = false;
    float value = NAN;
    uint32_t receivedAt = 0;
    uint32_t readAttempts = 0;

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
HardwarePoint hardwareHistory[hardwareHistoryCapacity];
size_t hardwareHistoryCount = 0, hardwareHistoryNext = 0;
uint32_t hardwareSequence = 0;
uint32_t hardwareRecorded[heatingMetricCount + 2]{};
uint32_t hardwareLogged[heatingMetricCount + 2]{};
bool sdReady = false;
std::atomic<bool> sdMaintenance{false};
uint32_t sdErrors = 0, lastSdFailure = 0;
uint32_t lastSdSuccess = 0;
bool sdStartupTestPassed = false;

HeatingReader heating;
TemperatureProbe probe1(temperaturePin1), probe2(temperaturePin2);

uint32_t sampleTimestamp(uint32_t receivedAt) {
    const time_t now = time(nullptr);
    if (now < 1704067200) return 0;
    return static_cast<uint32_t>(now - (millis() - receivedAt) / 1000);
}

void mountSdCard(bool writeTest = true) {
    const bool previousTest = sdStartupTestPassed;
    sdStartupTestPassed = false;
    sdReady = SD.begin(sdCsPin, SPI, 4000000) && SD.cardType() != CARD_NONE;
    if (!writeTest) {
        sdStartupTestPassed = sdReady && previousTest;
        return;
    }
    if (sdReady && !SD.exists("/logs")) sdReady = SD.mkdir("/logs");
    if (sdReady) {
        const char* path = "/logs/.startup-test.tmp";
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
    Serial.println(sdReady ? "microSD: bereit." : "microSD: nicht verfügbar. Karte und Verdrahtung prüfen.");
}

void initializeHardware() {
    heating.begin();
    probe1.begin();
    probe2.begin();
    SPI.begin(sdClockPin, sdMisoPin, sdMosiPin, sdCsPin);
    mountSdCard();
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
        if (metric.fresh(millis())) addHardwarePoint(i, metric.receivedAt, metric.value, 0);
    }
    if (probe1.valid) addHardwarePoint(heatingMetricCount, probe1.receivedAt, probe1.value, 60000);
    if (probe2.valid) addHardwarePoint(heatingMetricCount + 1, probe2.receivedAt, probe2.value, 60000);
}

// One CSV per UTC day. Raw read timestamps remain attached to every row.
bool logCsv(uint32_t timestamp, const char* source, const char* metric, float value, const char* unit) {
    if (sdMaintenance || !sdReady || !timestamp || (lastSdFailure && millis() - lastSdFailure < 30000)) return false;
    const time_t epoch = timestamp;
    tm date{};
    gmtime_r(&epoch, &date);
    char path[32], stamp[24], line[192];
    strftime(path, sizeof(path), "/logs/%Y-%m-%d.csv", &date);
    strftime(stamp, sizeof(stamp), "%Y-%m-%dT%H:%M:%SZ", &date);
    auto file = SD.open(path, FILE_APPEND);
    bool ok = bool(file);
    if (ok && file.size() == 0) {
        const char* header = "timestamp_utc,source,metric,value,unit\n";
        ok = file.print(header) == strlen(header);
    }
    const int length = snprintf(line, sizeof(line), "%s,%s,%s,%.4f,%s\n",
                                stamp, source, metric, value, unit);
    if (ok) ok = file.write(reinterpret_cast<const uint8_t*>(line), length) == size_t(length);
    file.close();
    if (!ok) {
        lastSdFailure = millis();
        ++sdErrors;
        Serial.println("microSD: Schreibfehler. Erneuter Versuch in 30 Sekunden.");
    } else {
        lastSdSuccess = millis();
    }
    return ok;
}

void logHardware() {
    if (sdMaintenance || !sdReady || heating.busy()) return;
    for (size_t i = 0; i < heatingMetricCount; ++i) {
        const auto& metric = heatingMetrics[i];
        if (!metric.fresh(millis()) || metric.receivedAt == hardwareLogged[i]) continue;
        char key[12];
        snprintf(key, sizeof(key), "0x%04X", metric.address);
        if (logCsv(sampleTimestamp(metric.receivedAt), "optolink", key, metric.value, metric.unit)) {
            hardwareLogged[i] = metric.receivedAt;
        }
    }
    TemperatureProbe* probes[] = {&probe1, &probe2};
    for (size_t i = 0; i < 2; ++i) {
        const auto& probe = *probes[i];
        const size_t id = heatingMetricCount + i;
        if (!probe.valid || (hardwareLogged[id] && probe.receivedAt - hardwareLogged[id] < 60000)) continue;
        const char* key = i == 0 ? "probe_gpio4" : "probe_gpio27";
        if (logCsv(sampleTimestamp(probe.receivedAt), "ds18b20", key, probe.value, "degC")) {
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
    while (sent < length && client.connected() && millis() - startedAt < 5000) {
        const size_t remaining = length - sent;
        const size_t chunk = remaining < 512 ? remaining : 512;
        const size_t written = boundedTcpWrite(client, reinterpret_cast<const uint8_t*>(content + sent), chunk, httpWriteTimeoutMs);
        sent += written;
        if (written != chunk) break;
        delay(1);
    }
    if (sent < length) client.stop();
}

void sendHardware(WebServer& web) {
    String json;
    json.reserve(6500);
    char part[384];
    snprintf(part, sizeof(part), "{\"optolink\":{\"syncs\":%lu,\"responses\":%lu,\"timeouts\":%lu,"
             "\"rejected\":%lu},\"sd\":{\"ready\":%s,\"errors\":%lu},\"fields\":[",
             static_cast<unsigned long>(heating.syncs), static_cast<unsigned long>(heating.responses),
             static_cast<unsigned long>(heating.timeouts), static_cast<unsigned long>(heating.rejected),
             sdReady ? "true" : "false", static_cast<unsigned long>(sdErrors));
    json += part;
    for (size_t i = 0; i < heatingMetricCount; ++i) {
        const auto& metric = heatingMetrics[i];
        char value[40] = "null";
        if (metric.fresh(millis())) snprintf(value, sizeof(value), "%.4f", metric.value);
        snprintf(part, sizeof(part), "%s{\"id\":%u,\"name\":\"%s\",\"unit\":\"%s\","
                 "\"address\":\"0x%04X\",\"binary\":%s,\"value\":%s,\"age\":%ld}",
                 i ? "," : "", unsigned(i), metric.name, metric.unit, metric.address,
                 metric.binary() ? "true" : "false", value,
                 metric.receivedAt ? static_cast<long>((millis() - metric.receivedAt) / 1000) : -1L);
        json += part;
    }
    TemperatureProbe* probes[] = {&probe1, &probe2};
    for (size_t i = 0; i < 2; ++i) {
        const auto& probe = *probes[i];
        char value[32] = "null";
        if (probe.valid) snprintf(value, sizeof(value), "%.4f", probe.value);
        snprintf(part, sizeof(part), ",{\"id\":%u,\"name\":\"%s\",\"unit\":\"°C\","
                 "\"address\":\"GPIO%d\",\"binary\":false,\"value\":%s,\"age\":%ld,\"devices\":%u}",
                 unsigned(heatingMetricCount + i), i == 0 ? temperatureName1 : temperatureName2, probe.gpio, value,
                 probe.receivedAt ? static_cast<long>((millis() - probe.receivedAt) / 1000) : -1L, probe.count);
        json += part;
    }
    json += "]}";
    web.sendHeader("Cache-Control", "no-store");
    sendBuffer(web, "application/json; charset=utf-8", json.c_str(), json.length());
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

void exportCsv(WebServer& web) {
    const String date = web.arg("date");
    bool valid = date.length() == 10;
    for (unsigned i = 0; valid && i < date.length(); ++i) {
        valid = i == 4 || i == 7 ? date[i] == '-' : isDigit(date[i]);
    }
    if (!valid) {
        web.send(400, "text/plain; charset=utf-8", "Datum als JJJJ-MM-TT angeben.");
        return;
    }
    if (sdMaintenance || !sdReady) {
        web.send(503, "text/plain; charset=utf-8", "microSD ist nicht verfügbar.");
        return;
    }
    auto file = SD.open("/logs/" + date + ".csv", FILE_READ);
    if (!file) {
        web.send(404, "text/plain; charset=utf-8", "Für diesen UTC-Tag liegt keine CSV-Datei vor.");
        return;
    }
    web.sendHeader("Content-Disposition", "attachment; filename=heizung-" + date + ".csv");
    web.setContentLength(file.size());
    web.send(200, "text/csv; charset=utf-8", "");
    auto client = web.client();
    uint8_t buffer[512];
    while (file.available() && client.connected()) {
        const size_t count = file.read(buffer, sizeof(buffer));
        if (!count || boundedTcpWrite(client, buffer, count, httpWriteTimeoutMs) != count) break;
        delay(1);
    }
    file.close();
}
