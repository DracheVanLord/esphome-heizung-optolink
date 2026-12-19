#pragma once
#include "hardware_config.h"

struct Diagnostic {
    const char* name;
    const char* state;
    String message;
};

Diagnostic checkProbe(const ProbeReading& probe, const char* name, bool expected) {
    if (!expected) return {name, "skipped", "In der Hardware-Konfiguration abgewählt."};
    if (probe.count == 0) return {name, "error", "Kein DS18B20 gefunden. GPIO, 3V3, GND und 4,7-kΩ-Pull-up prüfen."};
    if (probe.count != 1) return {name, "error", "An dieser Datenleitung wird genau ein Fühler erwartet."};
    if (!probe.readAttempts) {
        if (millis() < 10000) return {name, "pending", "Fühler erkannt. Erste Temperaturwandlung läuft."};
        return {name, "error", "Gerät erkannt, aber keine erste Temperatur erhalten. DS18B20-Typ und Datenleitung prüfen."};
    }
    if (!probe.valid) return {name, "error", "Temperatur konnte nicht gültig gelesen werden. Kontakt, Leitung oder Fühler prüfen."};
    if (millis() - probe.receivedAt > 35000) return {name, "error", "Seit mehr als 35 Sekunden kein neuer gültiger Wert."};
    if (probe.value == 85.0f) return {name, "warning", "Genau 85 °C kann der Einschaltwert des DS18B20 sein. Messung gegenprüfen."};
    return {name, "ok", "Fühler erkannt. Temperatur im gültigen Bereich."};
}

Diagnostic checkOptolink() {
    const char* name = "Optolink · Vitotronic KW2";
    if (!expectOptolink) return {name, "skipped", "In der Hardware-Konfiguration abgewählt."};
    if (heating.lastRejectedMetric >= 0) {
        const auto& rejected = heatingMetrics[heating.lastRejectedMetric];
        if (heating.lastRejectedAt > rejected.receivedAt && millis() - heating.lastRejectedAt < 120000) {
            return {name, "warning", "Ungültige Antwort bei 0x" + String(rejected.address, HEX) +
                ". Länge, Sync-Byte oder Wertebereich unplausibel. Wert verworfen."};
        }
    }
    const auto& identity = heatingMetrics[0];
    if (identity.fresh(millis()) && identity.value != 0x2098) {
        return {name, "warning", "Gerätekennung weicht von 0x2098 ab. Adresszuordnung zur eigenen Regelung prüfen."};
    }
    // Core temperature probes are required. Optional diagnostics such as exhaust temperature may be absent.
    for (size_t index : {size_t(1), size_t(3), size_t(5), size_t(6)}) {
        if (!heatingMetrics[index].fresh(millis())) {
            if (millis() < 180000) {
                return {name, "pending", "Warte auf Außen-, Kessel-, Speicher- und Vorlauftemperatur. Startprüfung bis zu 3 Minuten."};
            }
            return {name, "error", "Mindestens eine Kerntemperatur fehlt oder ist veraltet. Regelung, Lesekopf und Anschlüsse prüfen."};
        }
    }
    return {name, "ok", "Gültige Antworten und aktuelle Kerntemperaturen vorhanden."};
}

Diagnostic checkGovee(GoveeReceiver& receiver) {
    const char* name = "Govee H5179";
    if (!expectGovee) return {name, "skipped", "In der Hardware-Konfiguration abgewählt."};
    if (!receiver.started()) return {name, "error", "Bluetooth-Scan konnte nicht gestartet werden."};
    const auto room = receiver.latest();
    if (receiver.invalidAt() > uint32_t(room.received / 1000) &&
        millis() - receiver.invalidAt() < 120000) {
        return {name, "warning", "H5179 meldet einen Sensorfehler oder unplausible Temperatur-, Feuchte- oder Batteriewerte. Paket verworfen."};
    }
    if (!room.received) {
        if (millis() < 90000) return {name, "pending", "Aktiver Bluetooth-Scan läuft. Warte bis zu 90 Sekunden auf ein gültiges Paket."};
        return {name, "error", "Seit Start kein gültiges Paket. Thermometer, Batterie und Bluetooth-Reichweite prüfen."};
    }
    if ((esp_timer_get_time() - room.received) / 1000000 > 300) {
        return {name, "error", "Seit mehr als 5 Minuten kein gültiges Paket. Werte sind veraltet."};
    }
    return {name, "ok", "Gültige Temperatur-, Feuchte- und Batteriewerte empfangen."};
}

Diagnostic checkSdCard() {
    const char* name = "microSD · Lesen und Schreiben";
    if (!expectSdCard) return {name, "skipped", "In der Hardware-Konfiguration abgewählt."};
    if (sdMaintenance) return {name, "pending", "SD-Wartung läuft. Protokollierung pausiert bis zum erneuten Kartentest."};
    if (!sdReady) return {name, "error", "Karte nicht eingebunden. FAT32, Versorgung und SPI-Anschlüsse prüfen."};
    if (!sdStartupTestPassed) return {name, "error", "Testdatei konnte nicht korrekt geschrieben, zurückgelesen und entfernt werden."};
    if (lastSdFailure && lastSdFailure >= lastSdSuccess) {
        return {name, "error", "Beim Protokollieren trat ein Schreibfehler auf. Karte und freien Speicher prüfen."};
    }
    return {name, "ok", "Testdatei beim Start geschrieben und Inhalt erfolgreich zurückgelesen."};
}

Diagnostic checkRecording(GoveeReceiver& receiver){
    constexpr auto name="SD-Aufzeichnung";
    if(!expectSdCard)return {name,"skipped","SD-Aufzeichnung abgewählt."};
    if(sdMaintenance)return {name,"pending","Wartung läuft. Aufzeichnung pausiert."};
    if(!sdReady)return {name,"error","Keine SD-Karte verfügbar. Livewerte werden nicht auf SD gesichert."};
    static recording::Observer observers[channelCount]{};
    const uint32_t now=millis();
    unsigned active=0,problems=0,waiting=0;
    String missing;
    auto check=[&](size_t id,const char* label,uint32_t received,bool live,uint32_t interval){
        const auto written=recordingAck[id].load();
        const bool newer=!written || int32_t(received-written)>0;
        const bool late=observers[id].delayed(now,live,written,interval);
        if(!live)return;
        ++active;
        if(!written)++waiting;
        if(late&&newer){
            if(problems<3){if(problems)missing+=", ";missing+=label;}
            ++problems;
        }
    };
    const auto room=receiver.latest();
    const bool live=room.received && esp_timer_get_time()-room.received<90000000LL;
    for(unsigned i=0;i<3;++i)
        check(roomChannel+i,i==0?"Govee Temperatur":i==1?"Govee Feuchte":"Govee Batterie",
              uint32_t(room.received/1000),live,60000);
    check(heatingMetricCount,temperatureName1,probe1.receivedAt,probe1.valid,60000);
    check(heatingMetricCount+1,temperatureName2,probe2.receivedAt,probe2.valid,60000);
    for(size_t i=0;i<heatingMetricCount;++i){
        const auto& m=heatingMetrics[i];
        if(!unusedA1(m.address))check(i,m.name,m.receivedAt,m.fresh(now),m.interval);
    }
    if(problems){
        if(problems>3)missing+=" und "+String(problems-3)+" weitere";
        return {name,"error","Livewerte ohne rechtzeitige SD-Schreibbestätigung für "+missing+"."};
    }
    if(!active||waiting)return {name,"pending","Warte auf erste Messungen und SD-Schreibbestätigungen."};
    return {name,"ok",String(active)+" aktive Messreihen mit SD-Schreibbestätigung."};
}

bool startupFinished = false;

BoundedText diagnosticsJson(GoveeReceiver& receiver, bool flashReady, bool envelope=false) {
    const bool clockReady = time(nullptr) >= 1704067200;
    const Diagnostic checks[] = {
        checkProbe(probe1, temperatureName1, expectProbe1),
        checkProbe(probe2, temperatureName2, expectProbe2),
        checkOptolink(),
        checkGovee(receiver),
        checkSdCard(),
        checkRecording(receiver),
        {"Uhrzeit für die Aufzeichnung", clockReady ? "ok" : millis() < 90000 ? "pending" : "error",
         clockReady ? "Gültige Uhrzeit vorhanden." : "Warte auf NTP. Neue Zeitstempel können noch nicht sicher gespeichert werden."},
        {"Govee-Verlauf im internen Flash", (!flashReady||roomFlashFailed) ? "error" : "ok",
         !flashReady ? "Dateisystem nicht verfügbar." : roomFlashFailed ? "Letzter Schreibversuch im internen Flash fehlgeschlagen." :
         roomHistoryFiltered ? "Unplausible Altwerte übersprungen. Die Originaldaten bleiben erhalten." : "Dateisystem eingebunden."},
        {"Arbeitsspeicher", ESP.getFreeHeap() < 10000 ? "error" : ESP.getFreeHeap() < 18000 ? "warning" : "ok",
         String(ESP.getFreeHeap()) + " Bytes frei."}
    };
    unsigned errors = 0, warnings = 0, pending = 0;
    BoundedText json(dashboardJsonBuffer,sizeof dashboardJsonBuffer);
    json = envelope?"{\"type\":\"diagnostics\",\"data\":{\"checks\":[":"{\"checks\":[";
    bool first=true;
    for (const auto& check : checks) {
        errors += strcmp(check.state, "error") == 0;
        warnings += strcmp(check.state, "warning") == 0;
        pending += strcmp(check.state, "pending") == 0;
        if (!first) json += ",";
        first=false;
        json += "{\"name\":\"";
        json += check.name;
        json += "\",\"state\":\"";
        json += check.state;
        json += "\",\"message\":\"";
        json += check.message.c_str();
        json += "\"}";
    }
    if (!pending) startupFinished = true;
    char tail[160];
    snprintf(tail, sizeof(tail), "],\"errors\":%u,\"warnings\":%u,\"pending\":%u,\"startupComplete\":%s}",
             errors, warnings, pending, startupFinished ? "true" : "false");
    json += tail;
    if(envelope)json+='}';
    return json;
}

void sendDiagnostics(WebServer& web, GoveeReceiver& receiver, bool flashReady) {
    const auto json = diagnosticsJson(receiver, flashReady);
    if (!json.length()) {
        web.send(503, "text/plain", "Zu wenig Speicher fuer den Geraetestatus.");
        return;
    }
    web.sendHeader("Cache-Control", "no-store");
    sendBuffer(web, "application/json; charset=utf-8", json.c_str(), json.length());
}
