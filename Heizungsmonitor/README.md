# Heizungsmonitor für ESP32 · Windows-Start

Die Hardware-Firmware 2.0 aktiviert Optolink, DS18B20 an GPIO4 und GPIO27 sowie die optionale microSD-Protokollierung. Die aktuelle Anschluss- und Flash-Anleitung steht in [INBETRIEBNAHME.md](INBETRIEBNAHME.md). Die folgenden Abschnitte dokumentieren auch den vorherigen Demo-Einstieg.

Das Projekt ist für ein AZDelivery ESP32-WROOM-32 Dev Kit mit 38 Pins und USB-Seriell-Brücke CP2102 vorgesehen. PlatformIO verwendet das Profil `esp32dev` für den klassischen ESP32. Das Dashboard und seine Daten laufen im privaten WLAN direkt auf dem Board. Live-Daten und das separat gekennzeichnete **DEMO · SIMULATION**-Archiv sind in der Website getrennt. Die aktuelle Firmware bietet WebSocket-Push und eine SD-Formatierung mit zwei Bestätigungen, beschrieben in der Inbetriebnahme-Anleitung.

## 1. Vor dem Anschließen

1. Entpacke die ZIP vollständig, zum Beispiel nach `C:\ESP32\`. Öffne später den darin enthaltenen Ordner **Heizungsmonitor**, in dem `platformio.ini` liegt.
2. Installiere [Visual Studio Code](https://code.visualstudio.com/download). Öffne in VS Code **Erweiterungen** mit **Strg+Umschalt+X**, suche **PlatformIO IDE** (Herausgeber PlatformIO), installiere die Erweiterung und warte auf deren Einrichtung. Starte VS Code neu, falls dazu aufgefordert.
3. Wähle in VS Code **Datei → Ordner öffnen** und öffne **Heizungsmonitor**. Der erste Build lädt die in `platformio.ini` festgelegte ESP32-Plattform, den Compiler und das Arduino-Framework aus dem Internet.
4. Kopiere im Projektordner `include/wifi_secrets.example.h` nach `include/wifi_secrets.h`. Trage in der **Kopie** den exakten Namen und das Passwort deines privaten **2,4-GHz-WLANs** zwischen den Anführungszeichen ein. Ein gemeinsamer WLAN-Name für 2,4 und 5 GHz ist in Ordnung, sofern 2,4 GHz aktiv ist. In C++-Strings schreibst du ein Anführungszeichen als `\"` und einen Backslash als `\\`.
5. Klicke unten in VS Code in der PlatformIO-Leiste auf **✓ Build** oder links auf das PlatformIO-Symbol und dann unter **Project Tasks → esp32dev → General → Build**. Warte auf **SUCCESS**. Das geht bereits ohne USB-Verbindung. Ohne die lokale Secrets-Datei lässt sich ein Prüfbuild mit leeren Platzhaltern erstellen. Diese Firmware zeigt über USB einen Hinweis an, bis du die Datei anlegst, neu baust und hochlädst.

Die Secrets-Datei und der Build-Ordner stehen in `.gitignore`. Halte beide lokal. Nutze einen Ordner außerhalb von OneDrive oder anderen synchronisierten Verzeichnissen, wenn die Zugangsdaten nur auf dem PC liegen sollen. Das Passwort wird beim Build in die Firmware eingebettet. Teile deshalb weder die lokale Secrets-Datei noch daraus gebaute Binärdateien.

## 2. Einstecken und flashen

1. Ziehe das Board **vor dem Einstecken** vorsichtig aus dem Verpackungsschaum und lege es auf eine trockene, nicht leitende Unterlage. Die Pinleisten bleiben frei. Ein Reset oder vollständiges Löschen des Flashs vor dem Upload ist für diesen Einstieg nicht erforderlich.
2. Verbinde das Board direkt mit dem PC über ein **USB-C-Datenkabel**. Öffne den Windows-Geräte-Manager und prüfe unter **Anschlüsse (COM & LPT)**, welcher COM-Port beim Einstecken neu erscheint, beispielsweise COM5.
3. Klicke in VS Code auf **→ Upload** oder **Project Tasks → esp32dev → General → Upload**. PlatformIO erkennt den Port meist automatisch. Sind mehrere Geräte angeschlossen, ergänze in `platformio.ini` im bestehenden Abschnitt beispielsweise `upload_port = COM5` und `monitor_port = COM5`. Verwende deinen tatsächlichen Port.
4. Öffne nach **SUCCESS** den **Serial Monitor** in PlatformIO mit **115200 Baud**. Falls die Startmeldungen schon vorbei sind, drücke kurz **EN** oder **RST**. Warte auf die Zeile `Dashboard: http://…` und öffne diese Adresse im Browser auf einem Gerät im selben privaten Netz. Verwende ausdrücklich `http://`.
5. Prüfe das **DEMO · SIMULATION**-Badge und wähle einen Zeitraum und eine oder mehrere Kurven im Verlaufsdiagramm. Das Archiv enthält 289 Zeitpunkte im Zehnminutenraster über 48 Stunden und lässt sich als JSON herunterladen.

## Wenn etwas hakt

| Symptom | Vorgehen |
| --- | --- |
| Kein COM-Port | Ein bekanntes Datenkabel und einen anderen USB-Port direkt am PC probieren. Im Geräte-Manager auch **Andere Geräte** prüfen. Falls erforderlich, den [CP210x Universal Windows Driver von Silicon Labs](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers) herunterladen und entpacken. Dann beim betreffenden Gerät **Treiber aktualisieren → Auf meinem Computer nach Treibern suchen**, den entpackten Ordner auswählen und das Board erneut verbinden. |
| Port belegt | Den Serial Monitor und andere serielle Programme schließen. Den richtigen COM-Port wählen und den Upload erneut starten. |
| Upload bleibt bei `Connecting...` | **BOOT** gedrückt halten, kurz **EN/RST** drücken und loslassen. **BOOT** loslassen, sobald der Upload mit dem Schreiben beginnt. Nach erfolgreichem Upload bei Bedarf kurz **EN/RST** drücken. |
| Keine IP im Monitor | Exakten Dateinamen und Zugangsdaten lokal prüfen. Nach einer Änderung erneut **Upload** ausführen. Im Router prüfen, ob 2,4 GHz mit WPA2 oder WPA2/WPA3-Übergangsmodus aktiv ist. Die Firmware versucht ungefähr alle 30 Sekunden eine Verbindung. |
| IP sichtbar, Seite lädt nicht | Prüfen, ob Browsergerät und ESP32 im selben privaten Netz sind. Gastnetz, Client-Isolation oder ein VPN können den Zugriff verhindern. Nach einem Neustart die aktuelle IP im Monitor prüfen. |

## Betrieb und Erweiterung

- Der HTTP-Zugriff ist im privaten Netz ohne Anmeldung verfügbar. Richte keine Portweiterleitung ein. Firmware-Updates laufen in dieser Fassung per USB.
- `src/history.h` enthält das einmal erzeugte Demo-Archiv im Programmflash. Es bleibt beim Neustart unverändert und wird über `/api/history` ausgeliefert. `/api/status` liefert den Live-Gerätestatus.
- Die Datenpunktliste folgt dem [KW2-Referenzprojekt](https://github.com/Sparxx947/esphome-heizung-optolink#6-firmware). Die Optolink-Adressen dienen als Referenz. Für nicht verfügbare Werte zeigt das Dashboard einen Platzhalter. Der dortige HK2-Schreibparameter erscheint als Hinweis.
- Der geschätzte Ölverbrauch ergibt sich aus der Differenz der aufgezeichneten echten Brennerstunden und dem lokal im Browser gespeicherten Durchsatz.
- Geplante Anschlüsse für spätere Ausbaustufen. Optolink über UART2 mit RX GPIO16 und TX GPIO17, DS18B20 an GPIO4, microSD mit SCK GPIO18, MISO GPIO19, MOSI GPIO23 und CS GPIO13. Der erste ESP32 empfängt das Govee H5179 direkt per aktivem Bluetooth-Scan. Die Pinzuordnung ist eine Planungsgrundlage für die spätere Verdrahtung. Die aktuelle Hardware-Firmware initialisiert diese Schnittstellen. Der ursprüngliche Demo-Einstieg ist oben historisch dokumentiert.

Weitere Dokumentation bei [PlatformIO für VS Code](https://docs.platformio.org/en/stable/integration/ide/vscode.html) und zum [ESP32-Boardprofil](https://docs.platformio.org/en/stable/boards/espressif32/esp32dev.html).

## Govee H5179

Lege das eingeschaltete Thermometer für den ersten Test neben den ESP32 und öffne **Raumklima · Govee H5179**. Temperatur, Luftfeuchtigkeit und Batteriestand werden bei Empfang angezeigt. Nach fünf Minuten ohne Paket kennzeichnet die Website die letzten Werte als veraltet. Der Heizungsverlauf bleibt ein festes Demo-Archiv.

Der ESP32 verfolgt ab Start das erste passende Gerät. Bei mehreren Geräten kannst du in der lokalen WLAN-Headerdatei zusätzlich `#define GOVEE_ADDRESS "aa:bb:cc:dd:ee:ff"` mit der gewünschten Bluetooth-Adresse setzen und neu flashen. Das Paketformat orientiert sich am [govee-ble-Decoder](https://github.com/Bluetooth-Devices/govee-ble/blob/main/src/govee_ble/parser.py).

## Verlauf und Vergleich

Der ESP32 sammelt echte Raumtemperatur und Luftfeuchtigkeit ab dem Start mit höchstens einem neuen Bluetooth-Messpunkt pro Minute. Der ESP32 speichert die Raumwerte im internen Flash (LittleFS). Zwei rotierende Dateien halten 1.440 bis 2.880 Punkte, bei minütlichen Messungen etwa 24 bis 48 Stunden. Die Werte überstehen einen normalen Neustart. Für neue Zeitstempel synchronisiert sich der ESP32 über NTP mit pool.ntp.org oder time.cloudflare.com. Live-Werte sind schon vor der Zeitsynchronisierung sichtbar. Woche, Monat und Jahr zeigen die für den gewählten Zeitraum vorhandenen Punkte. Das Heizungsarchiv enthält 48 Stunden Demo-Daten im Flash.

Temperaturen teilen sich eine Grad-Celsius-Skala. Bei mehreren Einheiten wird pro Einheit eine eigene Höhenskala verwendet. Mittelwerte sind arithmetische Mittel der vorhandenen Punkte. Binäre Zustände und Startzähler werden ohne Mittelwert dargestellt. Für den Vergleich mit Raumwerten wird die gestrichelte Demo-Zeitachse an den letzten echten Raumwert angelegt.

## Automatische GitHub-Builds

Ein Push auf `main` mit Änderungen in diesem Ordner startet den Workflow **ESP32 Dashboard Firmware**. Der Workflow lässt sich auch manuell im Actions-Tab starten. Das Artefakt des neuesten erfolgreichen Laufs enthält `esp32-dashboard-full.bin` für Flash-Adresse `0x0`, `firmware.bin` für die App-Partition bei `0x10000` und SHA-256-Prüfsummen.

Der öffentliche Build verwendet die leere WLAN-Vorlage. Für Betrieb im eigenen WLAN lokal mit der ignorierten `include/wifi_secrets.h` neu bauen und per USB flashen. Die Pipeline installiert keine Firmware auf dem Gerät.
