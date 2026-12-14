#pragma once

struct SdProbeResult {
    uint32_t hz = 0, errorData = 0, sectors = 0;
    uint8_t errorCode = 0;
    const char* stage = "Initialisierung";
    const char* filesystem = "unbekannt";
    bool readable = false;
};
SdProbeResult sdProbeResults[3];
std::atomic<bool> sdProbeDone{false};
const char* sdProbeState = "idle";
const char* sdProbeMessage = "Noch kein Kartentest ausgeführt.";

const char* sdProbeErrorName(uint8_t code) {
    switch (code) {
        case SD_CARD_ERROR_NONE: return "NONE";
        case SD_CARD_ERROR_CMD0: return "CMD0";
        case SD_CARD_ERROR_CMD8: return "CMD8";
        case SD_CARD_ERROR_CMD9: return "CMD9";
        case SD_CARD_ERROR_CMD10: return "CMD10";
        case SD_CARD_ERROR_CMD17: return "CMD17";
        case SD_CARD_ERROR_CMD58: return "CMD58";
        case SD_CARD_ERROR_ACMD41: return "ACMD41";
        case SD_CARD_ERROR_READ_TOKEN: return "READ_TOKEN";
        case SD_CARD_ERROR_READ_TIMEOUT: return "READ_TIMEOUT";
        case SD_CARD_ERROR_READ_CRC: return "READ_CRC";
        default: return "OTHER";
    }
}

const char* sdProbeFilesystem(const uint8_t* sector) {
    if (sector[510] != 0x55 || sector[511] != 0xaa) return "unbekannt";
    if (memcmp(sector + 3, "EXFAT   ", 8) == 0) return "exFAT";
    // SdFat's formatter leaves the label suffix zero-filled instead of spaces.
    if (memcmp(sector + 82, "FAT32", 5) == 0) return "FAT32";
    if (memcmp(sector + 54, "FAT16", 5) == 0) return "FAT16";
    return "unbekannt";
}

// Only CID, CSD and existing sectors are read. No formatter, erase operation
// or filesystem write is called by the diagnostic worker.
void sdProbeWorker(void*) {
    constexpr uint32_t speeds[] = {400000, 1000000, 4000000};
    for (size_t i = 0; i < 3; ++i) {
        auto& result = sdProbeResults[i];
        result = SdProbeResult{};
        result.hz = speeds[i];
        beginSdSpi();
        SdSpiCard raw;
        cid_t cid{};
        uint8_t sector[512];
        bool ok = raw.begin(SdSpiConfig(sdCsPin, SHARED_SPI | USER_SPI_BEGIN, speeds[i], &SPI));
        if (ok) { result.stage = "Kartenkennung"; ok = raw.readCID(&cid); }
        if (ok) { result.stage = "Kapazität"; result.sectors = raw.sectorCount(); ok = result.sectors != 0; }
        if (ok) { result.stage = "Sektor 0"; ok = raw.readSector(0, sector); }
        if (ok) {
            result.filesystem = sdProbeFilesystem(sector);
            if (strcmp(result.filesystem, "unbekannt") == 0 && sector[510] == 0x55 && sector[511] == 0xaa) {
                // First MBR partition only. Treat a valid but unfamiliar layout
                // as unknown, never as a proven filesystem or hardware failure.
                const uint32_t first = uint32_t(sector[454]) | (uint32_t(sector[455]) << 8) |
                    (uint32_t(sector[456]) << 16) | (uint32_t(sector[457]) << 24);
                if (sector[450] && first && first < result.sectors) {
                    result.stage = "Partitionsanfang";
                    ok = raw.readSector(first, sector);
                    if (ok) result.filesystem = sdProbeFilesystem(sector);
                }
            }
        }
        result.readable = ok;
        if (ok) result.stage = "Lesetest bestanden";
        result.errorCode = raw.errorCode();
        result.errorData = raw.errorData();
        raw.end();
        vTaskDelay(1);
    }
    sdProbeDone.store(true);
    vTaskDelete(nullptr);
}

bool sdRecoverStartup=false;
void finishSdProbe() {
    if (!sdProbeDone.exchange(false)) return;
    beginSdSpi();
    // Only the automatic recovery of a failed power-on may complete the startup write check.
    if(sdRecoverStartup)mountSdCard(true,true);
    else mountSdCard(false);
    sdRecoverStartup=false;
    sdMaintenance.store(false);
    sdProbeState = "done";
    const auto& slow = sdProbeResults[0];
    const bool partial = !slow.readable && (sdProbeResults[1].readable || sdProbeResults[2].readable);
    if (slow.readable) {
        sdProbeMessage = strcmp(slow.filesystem, "exFAT") == 0
            ? "Karte antwortet und Sektoren sind lesbar. exFAT erkannt; die Protokollierung benötigt FAT32. Vor Änderungen Daten sichern."
            : !sdProbeResults[2].readable
            ? "Lesetest bei 400 kHz erfolgreich, bei 4 MHz fehlgeschlagen. Leitungen, Kontakte und Signalqualität prüfen."
            : "Karte und Sektoren bei 400 kHz und 4 MHz lesbar. Dateisystem und Schreibtest getrennt prüfen.";
    } else {
        sdProbeMessage = partial ? "Karte bei mindestens einem Versuch lesbar. Unterschiedliche Ergebnisse; Kontakte und Versorgung prüfen und Test wiederholen."
            : "Kartenkommunikation fehlgeschlagen. Fehlerstufe und Antwortbytes unten prüfen. Ein Dateisystemwechsel behebt keine fehlende Kartenantwort.";
    }
}

bool beginSdProbe() {
    DiskGuard guard;
    if (sdMaintenance || sdExporting || archiveIndexBusy) return false;
    sdFormatGuard.clear();
    sdMaintenance.store(true);
    sdReady = false;
    SD.end();
    sdProbeState = "running";
    sdProbeMessage = "Leseprüfung mit 100 kHz Initialisierung sowie 400 kHz, 1 MHz und 4 MHz Datentakt läuft.";
    if (xTaskCreate(sdProbeWorker, "sd-probe", 4096, nullptr, 1, nullptr) == pdPASS) return true;
    beginSdSpi();
    mountSdCard(false);
    sdMaintenance.store(false);
    sdProbeState = "error";
    sdProbeMessage = "Zu wenig Arbeitsspeicher zum Starten des Kartentests.";
    return false;
}

void sendSdProbe(WebServer& web) {
    String json;
    json.reserve(1600);
    json = String("{\"state\":\"") + sdProbeState + "\",\"busy\":" + (sdMaintenance ? "true" : "false") +
        ",\"message\":\"" + sdProbeMessage + "\",\"initializationHz\":100000,\"results\":[";
    if (strcmp(sdProbeState, "done") == 0) {
        for (size_t i = 0; i < 3; ++i) {
            const auto& r = sdProbeResults[i];
            char part[384];
            snprintf(part, sizeof(part), "%s{\"hz\":%lu,\"stage\":\"%s\",\"readable\":%s,\"bytes\":%llu,\"filesystem\":\"%s\",\"error\":%u,\"errorName\":\"%s\",\"response\":\"0x%08lX\"}",
                i ? "," : "", (unsigned long)r.hz, r.stage, r.readable ? "true" : "false",
                (unsigned long long)r.sectors * 512ULL, r.filesystem, r.errorCode,
                sdProbeErrorName(r.errorCode), (unsigned long)r.errorData);
            json += part;
        }
    }
    json += "]}";
    web.sendHeader("Cache-Control", "no-store");
    web.send(200, "application/json; charset=utf-8", json);
}

void registerSdProbeRoutes(WebServer& web) {
    web.on("/api/sd/diagnose", HTTP_GET, [&web] { sendSdProbe(web); });
    web.on("/api/sd/diagnose", HTTP_POST, [&web] {
        if (!sdRequestAllowed(web)) return;
        if (!beginSdProbe()) { sdJsonError(web, 503, sdProbeMessage); return; }
        web.sendHeader("Cache-Control", "no-store");
        web.send(202, "application/json", "{\"started\":true}");
    });
}
