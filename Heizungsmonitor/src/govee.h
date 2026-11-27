#pragma once
#include <BLEDevice.h>
#include <esp_bt.h>
#include <esp_timer.h>
#include <cstring>
#include <atomic>

struct RoomReading {
    int temperature, humidity, battery, rssi;
    int64_t received;
    char address[18];
};

class GoveeReceiver : public BLEAdvertisedDeviceCallbacks {
public:
    bool begin() {
        if (esp_bt_controller_get_status() == ESP_BT_CONTROLLER_STATUS_IDLE) {
            esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT);
            esp_bt_controller_config_t config = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
            config.mode = ESP_BT_MODE_BLE;
            if (esp_bt_controller_init(&config) != ESP_OK ||
                esp_bt_controller_enable(ESP_BT_MODE_BLE) != ESP_OK) return false;
        }
        BLEDevice::init("");
        scan = BLEDevice::getScan();
        scan->setActiveScan(true);
        scan->setInterval(100);
        // Leave airtime for the dashboard on the ESP32's shared 2.4 GHz radio.
        scan->setWindow(25);
        scan->setAdvertisedDeviceCallbacks(this, true, false);
        tick();
        initialized = scanRunning.load();
        return initialized;
    }

    void tick() {
        const auto now = millis();
        if (!scan || scanRunning.load() || (hasAttempted && now - lastAttempt < 21000)) return;
        hasAttempted = true;
        lastAttempt = now;
        scanRunning.store(true);
        if (!scan->start(20, [](BLEScanResults) { scanRunning.store(false); })) {
            scanRunning.store(false);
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
    BLEScan* scan = nullptr;
    static std::atomic<bool> scanRunning;
    std::atomic<unsigned> packetCount{0}, readingCount{0};
    uint32_t lastAttempt = 0;
    bool hasAttempted = false;
    bool initialized = false;
    std::atomic<uint32_t> rejectedAt{0};
    std::string classicAddress, compactAddress;

    void onResult(BLEAdvertisedDevice device) override {
        ++packetCount;
        // Inspect each manufacturer block, including scan-response blocks.
        const auto* payload = device.getPayload();
        const auto size = device.getPayloadLength();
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
        const auto address = device.getAddress().toString();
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
        RoomReading sample{temperature, humidity, battery, device.getRSSI(), esp_timer_get_time(), {}};
        memcpy(sample.address, address.c_str(), sizeof(sample.address));
        portENTER_CRITICAL(&lock);
        if (!reading.received || strcmp(reading.address, sample.address) == 0) {
            reading = sample;
            ++readingCount;
        }
        portEXIT_CRITICAL(&lock);
    }
};

std::atomic<bool> GoveeReceiver::scanRunning{false};
