#pragma once
// Only the block driver and formatter are included. Arduino SD remains the
// owner of mounted files; SdFat never mounts a parallel filesystem.
#include <FatLib/FatFormatter.h>
#include <SdCard/SdSpiCard.h>
#include <esp_system.h>
#include "sd_format_guard.h"

SdFormatGuard sdFormatGuard;
SdIdentity sdFormatTarget;
std::atomic<uint32_t> sdFormatWrites{0};
std::atomic<int> sdFormatResult{0};
enum class SdFormatState { Idle, Running, Success, Error };
SdFormatState sdFormatState = SdFormatState::Idle;
const char* sdFormatMessage = "Bereit. Die Formatierung benötigt zwei Bestätigungen.";

void beginSdSpi() { SPI.begin(sdClockPin, sdMisoPin, sdMosiPin, sdCsPin); }

bool identifySd(SdSpiCard& card, SdIdentity& identity) {
    cid_t cid{};
    if (!card.readCID(&cid)) return false;
    static_assert(sizeof(cid) == 16, "SD CID size");
    memcpy(identity.cid.data(), &cid, sizeof(cid));
    identity.sectors = card.sectorCount();
    return identity.sectors >= 7 * 2048; // FatFormatter supports cards larger than 6 MiB.
}

// Yield on every write so BLE, the web server and the idle watchdog continue
// while potentially thousands of FAT sectors are initialized.
class CooperativeSd : public FsBlockDeviceInterface {
public:
    explicit CooperativeSd(SdSpiCard& card) : raw(card) {}
    bool isBusy() override { return raw.isBusy(); }
    bool readSector(uint32_t s, uint8_t* p) override { return raw.readSector(s, p); }
    bool readSectors(uint32_t s, uint8_t* p, size_t n) override { return raw.readSectors(s, p, n); }
    uint32_t sectorCount() override { return raw.sectorCount(); }
    bool syncDevice() override { return raw.syncDevice(); }
    bool writeSector(uint32_t s, const uint8_t* p) override {
        const bool ok = raw.writeSector(s, p);
        if (ok) ++sdFormatWrites;
        vTaskDelay(1);
        return ok;
    }
    bool writeSectors(uint32_t s, const uint8_t* p, size_t n) override {
        for (size_t i = 0; i < n; ++i) if (!writeSector(s + i, p + i * 512)) return false;
        return true;
    }
private:
    SdSpiCard& raw;
};

void sdFormatWorker(void*) {
    SdSpiCard raw;
    SdIdentity actual;
    int result = -1;
    if (raw.begin(SdSpiConfig(sdCsPin, SHARED_SPI | USER_SPI_BEGIN, SD_SCK_MHZ(4), &SPI))) {
        if (identifySd(raw, actual) && actual == sdFormatTarget) {
            CooperativeSd cooperative(raw);
            FatFormatter formatter;
            uint8_t buffer[512];
            result = formatter.format(&cooperative, buffer) && raw.syncDevice() ? 1 : -2;
        } else result = -3;
    }
    raw.end();
    sdFormatResult.store(result);
    vTaskDelete(nullptr);
}

// Final mount and read/write check run on the normal loop. No worker owns SPI
// once its result is published, and all SD consumers remain gated until here.
void finishSdFormat() {
    const int result = sdFormatResult.exchange(0);
    if (!result) return;
    beginSdSpi();
    mountSdCard();
    if (result == 1 && sdReady && sdStartupTestPassed) {
        sdErrors = lastSdFailure = 0;
        lastSdSuccess = millis();
        memset(hardwareLogged, 0, sizeof(hardwareLogged));
        sdFormatState = SdFormatState::Success;
        sdFormatMessage = "Formatiert, eingebunden und Schreib-/Lesetest bestanden. Neue CSV-Dateien werden aufgezeichnet.";
    } else {
        sdFormatState = SdFormatState::Error;
        sdFormatMessage = result == -3 ? "Abgebrochen. Karte wurde gewechselt oder konnte nicht eindeutig erkannt werden."
            : result == -1 ? "Karte nicht erreichbar. Versorgung, Karte und Anschlüsse prüfen."
            : result == -2 ? "Formatierung fehlgeschlagen. Die Karte kann bereits teilweise überschrieben sein. Erneut prüfen."
            : "Formatierung beendet, aber Einbinden oder Schreib-/Lesetest fehlgeschlagen.";
    }
    sdMaintenance.store(false);
}

void sdJsonError(WebServer& web, int code, const char* message) {
    web.sendHeader("Cache-Control", "no-store");
    web.send(code, "application/json; charset=utf-8", String("{\"error\":\"") + message + "\"}");
}

bool sdRequestAllowed(WebServer& web) {
    // Cross-origin HTML forms cannot set this header. No CORS is enabled.
    const String origin = web.header("Origin");
    if (web.header("X-Heizungsmonitor") != "sd-format" ||
        (origin.length() && origin != "http://" + web.hostHeader())) {
        sdJsonError(web, 403, "Bitte die SD-Funktion direkt auf der lokalen Website verwenden.");
        return false;
    }
    if (!adminAuthorized(web))return false;
    if (sdMaintenance) {
        sdJsonError(web, 409, "SD-Wartung läuft bereits.");
        return false;
    }
    if(sdExporting||archiveIndexBusy){sdJsonError(web,409,"SD-Leseindex wird vorbereitet. Bitte kurz warten.");return false;}
    return true;
}

String newSdTicket() {
    char token[33];
    snprintf(token, sizeof(token), "%08lx%08lx%08lx%08lx", (unsigned long)esp_random(),
             (unsigned long)esp_random(), (unsigned long)esp_random(), (unsigned long)esp_random());
    return String(token);
}

void prepareSdFormat(WebServer& web) {
    DiskGuard guard;
    if (!sdRequestAllowed(web)) return;
    sdFormatGuard.clear();
    sdMaintenance.store(true);
    sdReady = false;
    SD.end();
    beginSdSpi();
    SdSpiCard raw;
    SdIdentity identity;
    const bool found = raw.begin(SdSpiConfig(sdCsPin, SHARED_SPI | USER_SPI_BEGIN, SD_SCK_MHZ(4), &SPI)) &&
        identifySd(raw, identity);
    raw.end();
    beginSdSpi();
    mountSdCard();
    sdMaintenance.store(false);
    if (!found) {
        sdJsonError(web, 422, "Keine geeignete Karte erkannt. SPI-Anschlüsse und Versorgung prüfen. Mindestens 7 MiB erforderlich.");
        return;
    }
    const String token = newSdTicket();
    sdFormatGuard.prepare(identity, token.c_str(), millis());
    char data[256];
    // Capacity is reported in bytes, not an invented amount of usable space.
    snprintf(data, sizeof(data), "{\"token\":\"%s\",\"bytes\":%llu,\"filesystem\":\"%s\",\"cardId\":\"%02X%02X%02X%02X\"}",
        token.c_str(), static_cast<unsigned long long>(identity.sectors) * 512ULL,
        identity.sectors < 0x400000 ? "FAT16" : "FAT32", identity.cid[9], identity.cid[10], identity.cid[11], identity.cid[12]);
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json", data);
}

void confirmSdFormat(WebServer& web) {
    if (!sdRequestAllowed(web)) return;
    const String next = newSdTicket();
    if (!sdFormatGuard.confirm(web.arg("token").c_str(), next.c_str(), millis())) {
        sdJsonError(web, 409, "Bestätigung abgelaufen oder ungültig. Bitte von vorn beginnen.");
        return;
    }
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json", String("{\"token\":\"") + next + "\"}");
}

void startSdFormat(WebServer& web) {
    DiskGuard guard;
    if (!sdRequestAllowed(web)) return;
    if(web.arg("confirmation")!="FORMATIEREN"){sdJsonError(web,400,"FORMATIEREN eingeben");return;}
    if (!sdFormatGuard.consume(web.arg("token").c_str(), millis())) {
        sdJsonError(web, 409, "Beide Bestätigungen erforderlich. Bitte von vorn beginnen.");
        return;
    }
    sdFormatTarget = sdFormatGuard.identity;
    sdMaintenance.store(true);
    sdReady = false;
    SD.end();
    beginSdSpi();
    sdFormatWrites.store(0);
    sdFormatState = SdFormatState::Running;
    sdFormatMessage = "Formatierung läuft. Stromversorgung beibehalten und Karte eingesteckt lassen.";
    if (xTaskCreate(sdFormatWorker, "sd-format", 6144, nullptr, 1, nullptr) != pdPASS) {
        sdFormatResult.store(-1);
        finishSdFormat();
        sdJsonError(web, 503, "Zu wenig Arbeitsspeicher zum Starten. Bitte erneut versuchen.");
        return;
    }
    web.sendHeader("Cache-Control", "no-store");
    web.send(202, "application/json", "{\"started\":true}");
}

void sendSdFormatStatus(WebServer& web) {
    const char* states[] = {"idle", "running", "success", "error"};
    const char* message = sdMaintenance && sdFormatState != SdFormatState::Running
        ? "SD-Kartentest läuft. Formatierung ist bis zum Abschluss gesperrt." : sdFormatMessage;
    char json[640];
    snprintf(json, sizeof(json), "{\"state\":\"%s\",\"busy\":%s,\"ready\":%s,\"writtenSectors\":%lu,\"message\":\"%s\"}",
        states[static_cast<unsigned>(sdFormatState)], sdMaintenance ? "true" : "false", sdReady ? "true" : "false",
        static_cast<unsigned long>(sdFormatWrites.load()), message);
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json; charset=utf-8", json);
}

void registerSdFormatRoutes(WebServer& web) {
    const char* headers[] = {"Origin", "X-Heizungsmonitor", "Accept-Encoding", "Cookie", "X-CSRF-Token", "X-Auth-Attempt", "Connection", "Range", "If-Range", "X-OTA-Offset", "Content-Type", "Content-Length"};
    web.collectHeaders(headers, sizeof(headers)/sizeof(headers[0]));
    web.on("/api/sd/prepare", HTTP_POST, [&web] { prepareSdFormat(web); });
    web.on("/api/sd/confirm", HTTP_POST, [&web] { confirmSdFormat(web); });
    web.on("/api/sd/format", HTTP_POST, [&web] { startSdFormat(web); });
    web.on("/api/sd/status", HTTP_GET, [&web] { sendSdFormatStatus(web); });
}
