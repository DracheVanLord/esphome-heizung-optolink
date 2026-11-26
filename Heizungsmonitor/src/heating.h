#pragma once
#include <Arduino.h>
#include <math.h>
#include "hardware_config.h"

struct HeatingMetric {
    const char* name;
    const char* unit;
    uint16_t address;
    uint8_t bytes;
    bool signedValue;
    float divisor, minimum, maximum;
    uint32_t interval;
    float value = NAN;
    uint32_t receivedAt = 0;
    uint32_t attemptedAt = 0;
    bool attempted = false;
    bool binary() const { return bytes == 1 && maximum == 1; }
    bool fresh(uint32_t now) const {
        return receivedAt && now - receivedAt <= interval * 3 + 30000;
    }
};

// KW2 addresses from the reference firmware. Unknown replies stay unavailable.
HeatingMetric heatingMetrics[] = {
    {"Gerätekennung", "", 0x00F8, 2, false, 1, 0, 65534, 1800000},
    {"Außentemperatur", "°C", 0x0800, 2, true, 10, -60, 60, 120000},
    {"Außentemperatur gedämpft", "°C", 0x5527, 2, true, 10, -60, 60, 600000},
    {"Kesseltemperatur", "°C", 0x0802, 2, true, 10, 0, 130, 60000},
    {"Kesselsolltemperatur", "°C", 0x5502, 2, true, 10, 0, 130, 300000},
    {"Warmwasserspeicher", "°C", 0x0804, 2, true, 10, 0, 100, 120000},
    {"Vorlauf 17B", "°C", 0x080C, 2, true, 10, 0, 130, 120000},
    {"Warmwasser-Solltemperatur", "°C", 0x6300, 1, false, 1, 30, 95, 600000},
    {"Brennerfreigabe", "Status", 0x0842, 1, false, 1, 0, 1, 30000},
    {"Brennerstörung D1", "Status", 0x0883, 1, false, 1, 0, 1, 120000},
    {"Sammelstörung", "Status", 0x0847, 1, false, 1, 0, 1, 120000},
    {"Speicherladepumpe", "Status", 0x0845, 1, false, 1, 0, 1, 120000},
    {"Zirkulationspumpe", "Status", 0x0846, 1, false, 1, 0, 1, 120000},
    {"Heizkreispumpe A1", "Status", 0x2906, 1, false, 1, 0, 1, 1800000},
    {"Heizkreispumpe M2", "Status", 0x3906, 1, false, 1, 0, 1, 120000},
    {"Brennerstarts gesamt", "Starts", 0x088A, 4, false, 1, 0, 4294967294.0f, 60000},
    {"Brennerstunden Stufe 1 gesamt", "h", 0x08A7, 4, false, 3600, 0, 1193046, 60000},
    {"Heizkurvenneigung M2", "", 0x3305, 1, false, 10, 0, 3.5f, 1800000},
    {"Heizkurvenniveau M2", "K", 0x3304, 1, true, 1, -13, 40, 1800000},
    {"Betriebsart M2 (Rohwert)", "", 0x3301, 1, false, 1, 0, 4, 600000},
    {"Raumsoll HK1", "°C", 0x2306, 1, false, 1, 3, 37, 600000},
    {"Raumsoll HK2", "°C", 0x3306, 1, false, 1, 3, 37, 300000},
    {"Ölverbrauch laut Regelung", "l", 0x7574, 4, false, 1000, 0, 4294967, 1800000},
    {"Abgastemperatur", "°C", 0x0808, 2, true, 10, 0, 500, 1800000},
};
constexpr size_t heatingMetricCount = sizeof(heatingMetrics) / sizeof(heatingMetrics[0]);

class HeatingReader {
public:
    void begin() {
        Serial2.setRxBufferSize(256);
        Serial2.begin(4800, SERIAL_8E2, optolinkRxPin, optolinkTxPin);
    }

    void tick() {
        const uint32_t now = millis();
        while (Serial2.available()) {
            const uint8_t byte = Serial2.read();
            if (pending >= 0) {
                if (used < sizeof(reply)) reply[used++] = byte;
                else malformed = true;
                lastByte = now;
            } else if (byte == 0x05) {
                ++syncs;
                // Read-only KW transaction. A single request follows each ENQ handshake.
                if (now - lastRequest < 5000) continue;
                for (size_t step = 0; step < heatingMetricCount; ++step) {
                    const size_t index = (nextMetric + step) % heatingMetricCount;
                    auto& metric = heatingMetrics[index];
                    if (metric.attempted && now - metric.attemptedAt < metric.interval) continue;
                    metric.attempted = true;
                    metric.attemptedAt = now;
                    pending = index;
                    nextMetric = (index + 1) % heatingMetricCount;
                    const uint8_t request[] = {0x01, 0xF7, uint8_t(metric.address >> 8),
                                               uint8_t(metric.address), metric.bytes};
                    Serial2.write(request, sizeof(request));
                    lastRequest = now;
                    used = 0;
                    malformed = false;
                    break;
                }
            }
        }
        if (pending < 0) return;
        const auto& metric = heatingMetrics[pending];
        // A quiet gap also exposes extra sync bytes instead of accepting them as payload.
        if (used >= metric.bytes && now - lastByte >= 40) {
            acceptReply(now);
            pending = -1;
        } else if (now - lastRequest >= 4000) {
            ++timeouts;
            pending = -1;
            Serial.printf("Optolink: Timeout bei 0x%04X\n", metric.address);
        }
    }

    bool busy() const { return pending >= 0; }
    uint32_t responses = 0, rejected = 0, timeouts = 0, syncs = 0;
    uint32_t lastResponse = 0;
    uint32_t lastRejectedAt = 0;
    int lastRejectedMetric = -1;

private:
    int pending = -1;
    size_t nextMetric = 0, used = 0;
    uint8_t reply[8]{};
    bool malformed = false;
    uint32_t lastRequest = 0, lastByte = 0;

    void acceptReply(uint32_t now) {
        auto& metric = heatingMetrics[pending];
        if (malformed || used != metric.bytes ||
            (metric.bytes == 1 && reply[0] == 0x05)) {
            ++rejected;
            lastRejectedAt = now;
            lastRejectedMetric = pending;
            return;
        }
        uint32_t raw = 0;
        bool allOnes = true;
        for (size_t i = 0; i < metric.bytes; ++i) {
            raw |= uint32_t(reply[i]) << (8 * i);
            allOnes = allOnes && reply[i] == 0xff;
        }
        int64_t decoded = metric.address == 0x00F8 ? (uint16_t(reply[0]) << 8) | reply[1] : raw;
        if (metric.signedValue && (raw & (1UL << (8 * metric.bytes - 1)))) {
            decoded -= 1LL << (8 * metric.bytes);
        }
        const float value = decoded / metric.divisor;
        if ((allOnes && !metric.signedValue) || value < metric.minimum || value > metric.maximum) {
            ++rejected;
            lastRejectedAt = now;
            lastRejectedMetric = pending;
            return;
        }
        metric.value = value;
        metric.receivedAt = now;
        lastResponse = now;
        ++responses;
        Serial.printf("Optolink 0x%04X: %.3f %s\n", metric.address, value, metric.unit);
    }
};
