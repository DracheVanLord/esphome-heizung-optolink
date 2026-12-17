#pragma once
#include <Arduino.h>
#include <math.h>
#include "hardware_config.h"
#include "coding_catalog.h"
#include "schedule.h"

struct HeatingMetric {
    const char* name;
    const char* unit;
    uint16_t address;
    uint8_t bytes;
    bool signedValue;
    float divisor, minimum, maximum;
    uint32_t interval;
    uint8_t profiles=15;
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
    {"Gerätekennung", "", 0x00F8, 4, false, 1, 0, 65534, 1800000, 15},
    {"Außentemperatur", "°C", 0x0800, 2, true, 10, -60, 60, 120000, 15},
    {"Außentemperatur gedämpft", "°C", 0x5527, 2, true, 10, -60, 60, 600000, 15},
    {"Kesseltemperatur", "°C", 0x0802, 2, true, 10, 0, 130, 60000, 15},
    {"Kesselsolltemperatur", "°C", 0x5502, 2, true, 10, 0, 130, 300000, 15},
    {"Warmwasserspeicher", "°C", 0x0804, 2, true, 10, 0, 100, 120000, 15},
    {"Vorlauf 17B", "°C", 0x080C, 2, true, 10, 0, 130, 120000, 15},
    {"Warmwasser-Solltemperatur", "°C", 0x6300, 1, false, 1, 10, 95, 600000, 15},
    {"Brennerfreigabe", "Status", 0x0842, 1, false, 1, 0, 1, 30000, 15},
    {"Brennerstörung D1", "Status", 0x0883, 1, false, 1, 0, 1, 120000, 15},
    {"Sammelstörung", "Status", 0x0847, 1, false, 1, 0, 1, 120000, 15},
    {"Speicherladepumpe", "Status", 0x0845, 1, false, 1, 0, 1, 120000, 15},
    {"Zirkulationspumpe", "Status", 0x0846, 1, false, 1, 0, 1, 120000, 15},
    {"Heizkreispumpe A1", "Status", 0x2906, 1, false, 1, 0, 1, 1800000, 15},
    {"Heizkreispumpe M2", "Status", 0x3906, 1, false, 1, 0, 1, 120000, 15},
    {"Brennerstarts gesamt", "Starts", 0x088A, 4, false, 1, 0, 4294967294.0f, 60000, 15},
    {"Brennerstunden Stufe 1 gesamt", "h", 0x08A7, 4, false, 3600, 0, 1193046, 60000, 15},
    {"Heizkurvenneigung M2", "", 0x3305, 1, false, 10, 0, 3.5f, 1800000, 15},
    {"Heizkurvenniveau M2", "K", 0x3304, 1, true, 1, -13, 40, 1800000, 15},
    {"Betriebsart M2 (Rohwert)", "", 0x3301, 1, false, 1, 0, 5, 600000, 15},
    {"Raumsoll HK1", "°C", 0x2306, 1, false, 1, 3, 37, 600000, 15},
    {"Raumsoll HK2", "°C", 0x3306, 1, false, 1, 3, 37, 300000, 15},
    {"Ölverbrauch laut Regelung", "l", 0x7574, 4, false, 1000, 0, 4294967, 1800000, 15},
    {"Raumsoll reduziert HK1", "°C", 0x2307, 1, false, 1, 3, 37, 600000, 15},
    {"Raumsoll reduziert HK2", "°C", 0x3307, 1, false, 1, 3, 37, 300000, 15},
    {"Betriebsprogramm A1 (Rohwert)", "", 0x2301, 1, false, 1, 0, 5, 120000, 15},
    {"Sparbetrieb A1", "", 0x2302, 1, false, 1, 0, 1, 120000, 15},
    {"Sparbetrieb M2", "", 0x3302, 1, false, 1, 0, 1, 120000, 15},
    {"Partybetrieb A1", "", 0x2303, 1, false, 1, 0, 1, 120000, 15},
    {"Partybetrieb M2", "", 0x3303, 1, false, 1, 0, 1, 120000, 15},
    {"Partysoll A1", "", 0x2308, 1, false, 1, 0, 37, 120000, 15},
    {"Partysoll M2", "", 0x3308, 1, false, 1, 0, 37, 120000, 15},
};
constexpr size_t heatingMetricCount = sizeof(heatingMetrics) / sizeof(heatingMetrics[0]);

struct HeatingStatus {
    uint32_t responses = 0, rejected = 0, timeouts = 0, syncs = 0;
    uint32_t lastResponse = 0;
    uint32_t lastRejectedAt = 0;
    int lastRejectedMetric = -1;

};
// Installed KW2 scheme 00:4 (M2 + DHW). Preserve all historical SD slot numbers.
constexpr unsigned firstScheduleGroup = 1; // M2, DHW, circulation
constexpr bool unusedA1(uint16_t address) {
    return address == 0x2906 || (address & 0xff00) == 0x2300 || (address & 0xff00) == 0x2700;
}

class HeatingReader : public HeatingStatus {
public:
    explicit HeatingReader(HeatingMetric* data = heatingMetrics) : metrics(data) {}
    void begin() {
        Serial2.setRxBufferSize(256);
        Serial2.begin(4800, SERIAL_8E2, optolinkRxPin, optolinkTxPin);
    }

    void tick() {
        const uint32_t now = millis();
        if (codingPosition>=0 && now-scanStarted>600000) {
            codingPosition=-1;if(pending < -1)pending=-1;
            scanState="scan_timeout";
        }
        if(schedulePosition>=0 && (!profileMask || now-scheduleStarted>600000)){schedulePosition=-1;if(pending==-4)pending=-1;}
        if(schedulePosition<0 && profileMask && !scanActive() && (!scheduleAttempted || now-scheduleStarted>=1800000))requestSchedules();
        for (unsigned budget = 64; budget && Serial2.available(); --budget) {
            const uint8_t byte = Serial2.read();
            if (pending != -1) {
                if(!used)firstReplyAt=now;
                if (used < sizeof(reply)) reply[used++] = byte;
                else malformed = true;
                lastByte = now;
            } else if (byte == 0x05) {
                ++syncs;
                // Read-only KW transaction. A single request follows each ENQ handshake.
                if (now - lastRequest < 500) continue;
                if(schedulePosition>=0 && scheduleTurn && codingPosition<0){
                    const uint16_t addr=scheduleAddress(schedulePosition/7,schedulePosition%7);
                    const uint8_t command[]={1,0xF7,uint8_t(addr>>8),uint8_t(addr),8};
                    Serial2.write(command,sizeof command);pending=-4;used=0;malformed=false;lastRequest=now;scheduleTurn=false;continue;
                }
                scheduleTurn=true;
                if (codingPosition>=0 && codeTurn) {
                    if(verifyRevision && verificationAttempts>=3){
                        codingPosition=-1;scanState="identity_timeout";continue;
                    }
                    const bool verify=verifyRevision;
                    const uint16_t addr=verify ? 0x00F8 : codingRegisters[codingPosition].address;
                    const uint8_t command[]={1,0xF7,uint8_t(addr>>8),uint8_t(addr),uint8_t(verify?4:codingRegisters[codingPosition].bytes)};
                    Serial2.write(command,sizeof(command));
                    pending=verify ? -2 : -3; used=0; malformed=false; lastRequest=now; codeTurn=false;
                    if(verify)++verificationAttempts;
                    continue;
                }
                codeTurn=true;
                for (size_t step = 0; step < heatingMetricCount; ++step) {
                    const size_t index = (nextMetric + step) % heatingMetricCount;
                    auto& metric = metrics[index];
                    if(unusedA1(metric.address) || (profileMask && !(metric.profiles&profileMask)))continue;
                    const uint32_t interval = metric.receivedAt == 0 || int32_t(metric.attemptedAt - metric.receivedAt) > 0
                        ? (metric.interval < 15000 ? metric.interval : 15000) : metric.interval;
                    if (metric.attempted && now - metric.attemptedAt < interval) continue;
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
        if(pending==-4){
            if(used>=8 && now-lastByte>=40){
                auto& sample=schedules[schedulePosition];
                if(used==8 && !malformed && validScheduleDay(reply)){memcpy(sample.bytes,reply,8);sample.at=now;sample.error=false;}
                else sample.error=true;
                ++schedulePosition;if(schedulePosition>=28)schedulePosition=-1;pending=-1;
            }else if(now-lastRequest>=4000){schedules[schedulePosition].error=true;++schedulePosition;if(schedulePosition>=28)schedulePosition=-1;pending=-1;}
            return;
        }
        if (pending < -1) {
            const size_t n=pending==-2 ? 4 : codingRegisters[codingPosition].bytes;
            if (used>=n && now-lastByte>=40) {
                if (pending==-2) {
                    const bool valid=used==4 && !malformed;
                    device=valid ? (reply[0]<<8)|reply[1] : 0;
                    revision=valid ? (reply[2]<<8)|reply[3] : 0;
                    profileMask=codingProfileMask(device,revision);
                    verifyRevision=false;
                    if(!profileMask){codingPosition=-1;scanState=valid?"unsupported_profile":"identity_invalid";}
                    else {scanState="reading";skipUnavailableCodes();}
                } else {
                    if (used==n && !malformed) {
                        int32_t v=n==1 ? reply[0] : (reply[1]<<8)|reply[0];
                        if (codingRegisters[codingPosition].signedValue)
                            v=n==1 ? int8_t(v) : int16_t(v);
                        if (!(reply[0]==0xff && (n==1 || reply[1]==0xff)))
                            codes[codingPosition]={v,now};
                    }
                    ++codingPosition;skipUnavailableCodes();
                }
                pending=-1;
            } else if (now-lastRequest>=2000) {
                if(pending==-2){
                    if(verificationAttempts>=3){codingPosition=-1;scanState="identity_timeout";}
                } else {++codingPosition;skipUnavailableCodes();}
                pending=-1;
            }
            return;
        }
        if (pending < 0) return;
        const auto& metric = metrics[pending];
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

    struct ScheduleSample {uint8_t bytes[8]{};uint32_t at=0;bool error=false;};
    ScheduleSample schedules[28]{};
    bool requestSchedules(){
        if(!profileMask || scanActive() || schedulePosition>=0 || busy())return false;
        schedulePosition=7*firstScheduleGroup;scheduleStarted=millis();scheduleAttempted=true;scheduleTurn=true;return true;
    }
    bool schedulesActive()const{return schedulePosition>=0;}
    struct CodeSample { int32_t value=0; uint32_t at=0; };
    CodeSample codes[codingCount]{};
    bool requestCodes() {
        if (codingPosition >= 0 || pending < -1 || schedulesActive()) return false;
        for(auto& c:codes) c={};
        scanStarted=millis(); device=0; revision=0; profileMask=0; verificationAttempts=0;
        codingPosition=0; verifyRevision=true; codeTurn=true;scanState="identifying";
        return true;
    }
    bool scanActive() const {return codingPosition>=0 || pending==-2 || pending==-3;}
    uint16_t revision=0;
    uint16_t device=0;
    uint8_t profileMask=0;
    const char* scanState="idle";
    const char* profileName() const {return codingProfileName(profileMask);}
    unsigned scanPosition() const {return codingPosition>=0?unsigned(codingPosition):codingCount;}
    bool busy() const { return pending != -1; }
private:
    int schedulePosition=-1;uint32_t scheduleStarted=0;bool scheduleAttempted=false,scheduleTurn=false;
    uint32_t scanStarted=0;
    bool verifyRevision=false, codeTurn=false;
    uint8_t verificationAttempts=0;
    int codingPosition=-1;
    HeatingMetric* metrics;
    int pending = -1;
    size_t nextMetric = 0, used = 0;
    uint8_t reply[8]{};
    bool malformed = false;
    uint32_t lastRequest = 0, lastByte = 0;
    uint32_t firstReplyAt=0;
    void skipUnavailableCodes(){
        while(codingPosition<int(codingCount) && (unusedA1(codingRegisters[codingPosition].address) || !(codingRegisters[codingPosition].profiles&profileMask)))++codingPosition;
        if(codingPosition==int(codingCount)){codingPosition=-1;scanState="complete";}
    }

    void acceptReply(uint32_t now) {
        auto& metric = metrics[pending];
        if (malformed || used != metric.bytes ||
            (metric.bytes == 1 && reply[0] == 0x05)) {
            ++rejected;
            lastRejectedAt = now;
            lastRejectedMetric = pending;
            return;
        }
        uint32_t raw = 0;
        bool allOnes = true;
        // Repeated ENQs arrive far apart. A valid counter may also contain 05 bytes.
        bool allSync = metric.bytes>1 && lastByte-firstReplyAt>100;
        for (size_t i = 0; i < metric.bytes; ++i) {
            raw |= uint32_t(reply[i]) << (8 * i);
            allOnes = allOnes && reply[i] == 0xff;
            allSync = allSync && reply[i] == 0x05;
        }
        int64_t decoded = metric.address == 0x00F8 ? (uint16_t(reply[0]) << 8) | reply[1] : raw;
        if (metric.signedValue && (raw & (1UL << (8 * metric.bytes - 1)))) {
            decoded -= 1LL << (8 * metric.bytes);
        }
        const float value = decoded / metric.divisor;
        if (allSync || (metric.address == 0x00F8 && (raw == 0 || (raw & 0xffff) == 0x0505)) || (allOnes && !metric.signedValue) || value < metric.minimum || value > metric.maximum) {
            ++rejected;
            lastRejectedAt = now;
            lastRejectedMetric = pending;
            return;
        }
        if(metric.address==0x00F8){
            device=(reply[0]<<8)|reply[1];revision=(reply[2]<<8)|reply[3];
            profileMask=codingProfileMask(device,revision);
        }
        metric.value = value;
        metric.receivedAt = now;
        lastResponse = now;
        ++responses;
        Serial.printf("Optolink 0x%04X: %.3f %s\n", metric.address, value, metric.unit);
    }
};
