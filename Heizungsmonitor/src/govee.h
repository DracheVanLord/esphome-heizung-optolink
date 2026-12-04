#pragma once
#include <NimBLEDevice.h>
#include <esp_timer.h>
#include <cstring>
#include <atomic>

struct RoomReading {
    int temperature, humidity, battery, rssi;
    int64_t received;
    char address[18];
};

class GoveeReceiver : public NimBLEAdvertisedDeviceCallbacks {
public:
    bool begin() {
        NimBLEDevice::init("");
        scan = NimBLEDevice::getScan();
        scan->setMaxResults(0);
        scan->setActiveScan(true);
        scan->setInterval(320);
        // Leave airtime for the dashboard on the ESP32's shared 2.4 GHz radio.
        scan->setWindow(30);
        scan->setAdvertisedDeviceCallbacks(this, true);
        tick();
        return initialized.load();
    }

    void tick() {
        const uint32_t now=millis();
        // After identity discovery, readings arrive in manufacturer adverts.
        // Preserve the address caches and avoid further active scan requests.
        if(scan&&!passive&&readingCount.load()){
            scan->stop();scan->setActiveScan(false);passive=true;hasAttempted=false;
            Serial.println("Govee: Identitaet bekannt, passiver BLE-Empfang.");
        }
        if (!scan || (hasAttempted && now-lastAttempt<5000)) return;
        const bool active=scan->isScanning();
        const bool silent=now-lastPacketAt.load()>45000 && now-lastAttempt>45000;
        if(active && !silent)return;
        hasAttempted=true;
        lastAttempt=now;
        if(active)scan->stop();
        if(scan->start(0,static_cast<void (*)(NimBLEScanResults)>(nullptr))){
            initialized=true;
        }
    }

    unsigned packets() const {
        return packetCount.load();
    }

    unsigned readings() const {
        return readingCount.load();
    }

    uint32_t invalidAt() const { return rejectedAt.load(); }
    bool started() const { return initialized; }

    RoomReading latest() {
        portENTER_CRITICAL(&lock);
        const auto snapshot = reading;
        portEXIT_CRITICAL(&lock);
        return snapshot;
    }

private:
    portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
    RoomReading reading{};
    NimBLEScan* scan = nullptr;
    std::atomic<uint32_t> lastPacketAt{0};
    std::atomic<unsigned> packetCount{0}, readingCount{0};
    uint32_t lastAttempt = 0;
    bool hasAttempted = false;
    bool passive = false;
    std::atomic<bool> initialized{false};
    std::atomic<uint32_t> rejectedAt{0};
    std::string classicAddress, compactAddress;

    void onResult(NimBLEAdvertisedDevice* device) override {
        ++packetCount;
        lastPacketAt=millis();
        // Inspect each manufacturer block, including scan-response blocks.
        const auto* payload = device->getPayload();
        const auto size = device->getPayloadLength();
        bool classicName = false, compactName = false;
        const uint8_t* classic = nullptr;
        const uint8_t* classicFallback = nullptr;
        const uint8_t* compact = nullptr;
        for (size_t pos = 0; pos < size;) {
            const size_t length = payload[pos++];
            if (!length || length > size - pos) break;
            const uint8_t type = payload[pos];
            const auto* bytes = payload + pos + 1;
            if (type == 0x08 || type == 0x09) {
                const std::string name(reinterpret_cast<const char*>(bytes), length - 1);
                classicName |= name.find("H5179") != std::string::npos;
                compactName |= name.find("GV5179") != std::string::npos;
            } else if (type == 0xff && length == 12) {
                if (bytes[0] == 0x01 && bytes[1] == 0x88) classic = bytes;
                else if (bytes[0] != 0x4c || bytes[1] != 0) classicFallback = bytes;
            } else if (type == 0xff && length == 9 && bytes[0] == 1 && bytes[1] == 0) {
                compact = bytes;
            }
            pos += length;
        }
        const auto address = device->getAddress().toString();
#ifdef GOVEE_ADDRESS
        if (strcasecmp(address.c_str(), GOVEE_ADDRESS) != 0) return;
#endif
        if (classicName) classicAddress = address;
        if (compactName) compactAddress = address;
        if (!classic && address == classicAddress) classic = classicFallback;
        int temperature, humidity, battery;
        if (classic) {
            const int raw = classic[6] | (classic[7] << 8);
            temperature = raw >= 32768 ? raw - 65536 : raw;
            humidity = classic[8] | (classic[9] << 8);
            battery = classic[10];
        } else if (compact && address == compactAddress) {
            const int raw = (compact[4] << 16) | (compact[5] << 8) | compact[6];
            const int magnitude = raw & 0x7fffff;
            if (compact[7] & 0x80) {
                rejectedAt.store(millis());
                return;
            }
            temperature = (magnitude / 1000) * ((raw & 0x800000) ? -10 : 10);
            humidity = (magnitude % 1000) * 10;
            battery = compact[7] & 0x7f;
        } else {
            return;
        }
        if (temperature < -5000 || temperature > 8000 || humidity > 10000 || battery > 100) {
            rejectedAt.store(millis());
            return;
        }
        RoomReading sample{temperature, humidity, battery, device->getRSSI(), esp_timer_get_time(), {}};
        memcpy(sample.address, address.c_str(), sizeof(sample.address));
        portENTER_CRITICAL(&lock);
        if (!reading.received || strcmp(reading.address, sample.address) == 0) {
            reading = sample;
            ++readingCount;
        }
        portEXIT_CRITICAL(&lock);
    }
};
