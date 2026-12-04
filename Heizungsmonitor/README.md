# Heizungsmonitor für ESP32 · Windows-Start

**Gerät am 05.12.2026 auf die erste Version 2.4.0 zurückgesetzt (`e719c57`). Kandidaten bis 2.5.12 haben die Stabilitätsprüfung nicht bestanden.** Der neue SD-Dateiscanner verursachte in 2.5.10 einen nachgewiesenen Absturz bei einer fehlgeschlagenen Speicherreservierung. Er liest die Dateien jetzt in einem Durchlauf mit geprüften kleinen Reservierungen ein. Dateiliste und Tagesaufbereitung laufen nur bei Bedarf in getrennten Arbeitsschritten; deren Arbeitsspeicher wird danach freigegeben. Bei Speicherdruck bricht die Aufbereitung ab und bleibt wiederholbar. Auch 2.5.11 zeigte im längeren Test noch Verbindungsfehler. 2.5.12 kehrt deshalb zum ursprünglichen SDK-Ablauf des Webservers ohne experimentelle HTTP-Wiederverwendung zurück. Auch diese Rücknahme beseitigte die Ausfälle nicht. Die folgenden 2.5-Funktionen beschreiben daher den Entwicklungsstand dieses Entwurfs und sind auf dem wiederhergestellten Gerät vorerst nicht aktiv. Ergebnisse und Rückfallstand stehen in der [Roadmap](../ROADMAP.md).

Historische Kurven stehen ohne aktuelle Optolink-Verbindung zur Verfügung: Der Kurvenkatalog benötigt keine Live-Abfrage, Zusatzarchive und Zeitraum-Summen können den Hauptverlauf nicht mehr vollständig blockieren. Die Website lädt begrenzte, wiederholbare Programmteile. SD-Verläufe verwenden einen wiederverwendbaren Leseindex; die Tagesauswahl berücksichtigt Berliner Mitternacht und die Zeitumstellung. Die Öl-Schätzung verwendet dauerhaft gespeicherte Brennerstunden. [Bedienung, Datenbasis und Grenzen](SD-ARCHIV.md).

2.5.4 korrigiert ein ungültiges führendes Komma in der WebSocket-Statusnachricht. Mess- und Statusnachrichten verwenden gemeinsam einen begrenzten Sendepuffer statt wiederholter großer Heap-Reservierungen. Der Archiv-Arbeitsbereich enthält nur noch eine Stunde gleichzeitig; die drei Tagesabschnitte werden aus den gespeicherten Stundenstatistiken zusammengesetzt. Das SD-Indexformat und die ursprünglichen Messdateien bleiben erhalten. Die HTTP-Wiederverwendung aus 2.5.5 ist im aktuellen Kandidaten zurückgenommen.

Die erste Aufbereitung eines alten Tages benötigt Zeit: In früheren begrenzten Gerätetests etwa 81–124 Sekunden für eine Tagesdatei mit rund 1,3 MB. Danach kamen einzelne Summenabfragen in etwa 0,4–0,7 Sekunden; der erste vollständige kompakte Messpunktabruf brauchte noch 21–33 Sekunden. Fertige historische Abfragen werden zwischengespeichert, große Zeiträume verwenden gewichtete Zusammenfassungen. Das sind Messwerte der damaligen Kandidaten, keine zugesicherten Ladezeiten der aktuellen Fassung.

Anmeldung, USB-Passwortdialog und lesende Wochenpläne sind in der [Anleitung mit offenen Tests](PASSWORT-UND-ZEITPLAENE.md) beschrieben. Die erfolglosen Änderungen an Access-Point-Auswahl und BLE-Start wurden für den Vergleich zurückgenommen: Es gelten wieder SDK-FAST_SCAN, der ursprüngliche aktive BLE-Scan mit 25 ms Fenster je 100 ms und der frühere Startablauf. Es findet kein vorsorglicher AP-Wechsel nach Signalstärke statt. Gateway-Tests werden nur ausdrücklich über USB angefordert. Kurze Verbindungsabbrüche zwischen zwei Schleifendurchläufen starten die lokalen HTTP-/WebSocket-Listener neu. Ein Browser-Vorabkontakt ohne Anfrage wird nach 250 ms geschlossen. Die automatische ARP-Ankündigung aus dem erfolglosen Vergleichstest 2.5.2 ist wieder entfernt; ein einzelner USB-Diagnosebefehl bleibt verfügbar. Neu eingetroffene Govee-Werte lösen keine erneute Sortierung unveränderter Brennerzähler aus. Kontrollierte AP-Ausfall- und Langzeittests bleiben offen. Neue Heizungsübertragungen bleiben gesperrt.

Version 2.3.5 ergänzt einklappbare Bereiche, kategorisierte Kurven, freie Berliner Zeiträume und dokumentierte Codierdetails. Heizungssteuerung und Expertenmodus sind ausschließlich als geschützte Simulation vorbereitet; reale Schreibzugriffe bleiben gesperrt. Siehe [Bedienung 2.3](BEDIENUNG-2.3.md) und [Schreibzugriff](SCHREIBZUGRIFF.md). Das Dashboard zeigt archivierte Messwerte direkt von der SD-Karte und exportiert Messwerte und Codierstände gemeinsam. Die Bedienung und das Dateiformat beschreibt [SD-Verlauf und Analyse-JSON](SD-ARCHIV.md). Firmware 2.1 ergänzte unabhängige Erfassung, Offline-Aufzeichnung, Fühlerkalibrierung und den lesenden Codiervergleich. Die Bedienung ist in [Betrieb mit Version 2.1](BETRIEB-2.1.md) beschrieben. Sie aktiviert Optolink, DS18B20 an GPIO4 und GPIO27 sowie die optionale microSD-Protokollierung. Die aktuelle Anschluss- und Flash-Anleitung steht in [INBETRIEBNAHME.md](INBETRIEBNAHME.md).

Das Projekt ist für ein AZDelivery ESP32-WROOM-32 Dev Kit mit 38 Pins und USB-Seriell-Brücke CP2102 vorgesehen. PlatformIO verwendet das Profil `esp32dev` für den klassischen ESP32. Das Dashboard und seine Daten laufen im privaten WLAN direkt auf dem Board. Die Website zeigt ausschließlich echte Messdaten. Fehlende Messwerte werden als solche angezeigt, Verläufe entstehen aus empfangenen Messungen. Die aktuelle Firmware bietet WebSocket-Push und eine SD-Formatierung im eingeklappten Wartungsbereich mit Besitzer-Schlüssel, dem Wort FORMATIEREN und zwei Bestätigungen, beschrieben in der Inbetriebnahme-Anleitung.

## 1. Vor dem Anschließen

1. Entpacke die ZIP vollständig, zum Beispiel nach `C:\ESP32\`. Öffne später den darin enthaltenen Ordner **Heizungsmonitor**, in dem `platformio.ini` liegt.
2. Installiere [Visual Studio Code](https://code.visualstudio.com/download). Öffne in VS Code **Erweiterungen** mit **Strg+Umschalt+X**, suche **PlatformIO IDE** (Herausgeber PlatformIO), installiere die Erweiterung und warte auf deren Einrichtung. Starte VS Code neu, falls dazu aufgefordert.
3. Wähle in VS Code **Datei → Ordner öffnen** und öffne **Heizungsmonitor**. Der erste Build lädt die in `platformio.ini` festgelegte ESP32-Plattform, den Compiler und das Arduino-Framework aus dem Internet.
4. Kopiere im Projektordner `include/wifi_secrets.example.h` nach `include/wifi_secrets.h`. Trage in der **Kopie** den exakten Namen und das Passwort deines privaten **2,4-GHz-WLANs** zwischen den Anführungszeichen ein. Ein gemeinsamer WLAN-Name für 2,4 und 5 GHz ist in Ordnung, sofern 2,4 GHz aktiv ist. In C++-Strings schreibst du ein Anführungszeichen als `\"` und einen Backslash als `\\`.
5. Klicke unten in VS Code in der PlatformIO-Leiste auf **✓ Build** oder links auf das PlatformIO-Symbol und dann unter **Project Tasks → esp32dev → General → Build**. Warte auf **SUCCESS**. Das geht bereits ohne USB-Verbindung. Ohne die lokale Secrets-Datei lässt sich ein Prüfbuild mit leeren Platzhaltern erstellen. Ohne WLAN läuft die lokale SD-Erfassung weiter. Für den Zugriff auf die Website mit deinen lokalen Zugangsdaten neu bauen und hochladen.

Die Secrets-Datei und der Build-Ordner stehen in `.gitignore`. Halte beide lokal. Nutze einen Ordner außerhalb von OneDrive oder anderen synchronisierten Verzeichnissen, wenn die Zugangsdaten nur auf dem PC liegen sollen. Das Passwort wird beim Build in die Firmware eingebettet. Teile deshalb weder die lokale Secrets-Datei noch daraus gebaute Binärdateien.

## 2. Einstecken und flashen

1. Ziehe das Board **vor dem Einstecken** vorsichtig aus dem Verpackungsschaum und lege es auf eine trockene, nicht leitende Unterlage. Die Pinleisten bleiben frei. Ein Reset oder vollständiges Löschen des Flashs vor dem Upload ist für diesen Einstieg nicht erforderlich.
2. Verbinde das Board direkt mit dem PC über ein **USB-C-Datenkabel**. Öffne den Windows-Geräte-Manager und prüfe unter **Anschlüsse (COM & LPT)**, welcher COM-Port beim Einstecken neu erscheint, beispielsweise COM5.
3. Klicke in VS Code auf **→ Upload** oder **Project Tasks → esp32dev → General → Upload**. PlatformIO erkennt den Port meist automatisch. Sind mehrere Geräte angeschlossen, ergänze in `platformio.ini` im bestehenden Abschnitt beispielsweise `upload_port = COM5` und `monitor_port = COM5`. Verwende deinen tatsächlichen Port.
4. Öffne nach **SUCCESS** den **Serial Monitor** in PlatformIO mit **115200 Baud**. Falls die Startmeldungen schon vorbei sind, drücke kurz **EN** oder **RST**. Warte auf die Zeile `Dashboard: http://…` und öffne diese Adresse im Browser auf einem Gerät im selben privaten Netz. Verwende ausdrücklich `http://`.
5. Prüfe das **LIVE · WEBSOCKET**-Badge und wähle einen Zeitraum und eine oder mehrere Kurven im Verlaufsdiagramm. Bei fehlender WebSocket-Verbindung verwendet die Website HTTP-Abfragen. Das Diagramm zeigt die bereits erfassten echten Messpunkte.

## Wenn etwas hakt

| Symptom | Vorgehen |
| --- | --- |
| Kein COM-Port | Ein bekanntes Datenkabel und einen anderen USB-Port direkt am PC probieren. Im Geräte-Manager auch **Andere Geräte** prüfen. Falls erforderlich, den [CP210x Universal Windows Driver von Silicon Labs](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers) herunterladen und entpacken. Dann beim betreffenden Gerät **Treiber aktualisieren → Auf meinem Computer nach Treibern suchen**, den entpackten Ordner auswählen und das Board erneut verbinden. |
| Port belegt | Den Serial Monitor und andere serielle Programme schließen. Den richtigen COM-Port wählen und den Upload erneut starten. |
| Upload bleibt bei `Connecting...` | **BOOT** gedrückt halten, kurz **EN/RST** drücken und loslassen. **BOOT** loslassen, sobald der Upload mit dem Schreiben beginnt. Nach erfolgreichem Upload bei Bedarf kurz **EN/RST** drücken. |
| Keine IP im Monitor | Exakten Dateinamen und Zugangsdaten lokal prüfen. Nach einer Änderung erneut **Upload** ausführen. Im Router prüfen, ob 2,4 GHz mit WPA2 oder WPA2/WPA3-Übergangsmodus aktiv ist. Die Firmware versucht ungefähr alle 30 Sekunden eine Verbindung. |
| IP sichtbar, Seite lädt nicht | Prüfen, ob Browsergerät und ESP32 im selben privaten Netz sind. Gastnetz, Client-Isolation oder ein VPN können den Zugriff verhindern. Nach einem Neustart die aktuelle IP im Monitor prüfen. |

## Betrieb und Erweiterung

- Der lesende HTTP-Zugriff ist im privaten Netz ohne Anmeldung verfügbar. Ab Entwicklungsversion 2.4 benötigen sämtliche administrativen POST-Anfragen eine Anmeldung mit Sitzung und CSRF-Schutz; ein manueller Besitzer-Schlüssel wird nicht mehr verwendet. Richte keine Portweiterleitung ein. Firmware-Updates laufen in dieser Fassung per USB.
- `/api/room/history` liefert den gespeicherten Govee-Verlauf, `/api/hardware/history` die erfassten Hardware-Messpunkte und `/api/status` den Live-Gerätestatus.
- Die Datenpunktliste folgt dem [KW2-Referenzprojekt](https://github.com/Sparxx947/esphome-heizung-optolink#6-firmware). Die Optolink-Adressen dienen als Referenz. Für nicht verfügbare Werte zeigt das Dashboard einen Platzhalter.
- Der geschätzte Ölverbrauch ergibt sich aus der Differenz der aufgezeichneten echten Brennerstunden und dem konfigurierten Durchsatz.
- Anschlüsse der Hardware-Firmware. Optolink über UART2 mit RX GPIO16 und TX GPIO17, DS18B20 an GPIO4 und GPIO27, microSD mit SCK GPIO18, MISO GPIO19, MOSI GPIO23 und CS GPIO13. Der erste ESP32 empfängt das Govee H5179 direkt per aktivem Bluetooth-Scan. Die aktuelle Hardware-Firmware initialisiert diese Schnittstellen.

Weitere Dokumentation bei [PlatformIO für VS Code](https://docs.platformio.org/en/stable/integration/ide/vscode.html) und zum [ESP32-Boardprofil](https://docs.platformio.org/en/stable/boards/espressif32/esp32dev.html).

## Govee H5179

Lege das eingeschaltete Thermometer für den ersten Test neben den ESP32 und öffne **Raumklima**. Temperatur, Luftfeuchtigkeit und Batteriestand werden bei Empfang angezeigt. Nach fünf Minuten ohne Paket kennzeichnet die Website die letzten Werte als veraltet. Die Heizungswerte stammen aus Optolink und den angeschlossenen Fühlern.

Der ESP32 verfolgt ab Start das erste passende Gerät. Bei mehreren Geräten kannst du in der lokalen WLAN-Headerdatei zusätzlich `#define GOVEE_ADDRESS "aa:bb:cc:dd:ee:ff"` mit der gewünschten Bluetooth-Adresse setzen und neu flashen. Das Paketformat orientiert sich am [govee-ble-Decoder](https://github.com/Bluetooth-Devices/govee-ble/blob/main/src/govee_ble/parser.py).

## Verlauf und Vergleich

Der ESP32 sammelt echte Raumtemperatur und Luftfeuchtigkeit ab dem Start mit höchstens einem neuen Bluetooth-Messpunkt pro Minute. Der ESP32 speichert die Raumwerte im internen Flash (LittleFS). Zwei rotierende Dateien halten 1.440 bis 2.880 Punkte, bei minütlichen Messungen etwa 24 bis 48 Stunden. Die Werte überstehen einen normalen Neustart. Für neue Zeitstempel synchronisiert sich der ESP32 über NTP mit pool.ntp.org oder time.cloudflare.com. Live-Werte sind schon vor der Zeitsynchronisierung sichtbar. Woche, Monat und Jahr zeigen die für den gewählten Zeitraum vorhandenen Punkte. Der Hardware-Verlauf ergänzt die 512 jüngsten RAM-Punkte um den gewählten Zeitraum von der SD-Karte. Vollständige Tagesdateien und bereichsbezogene Analysearchive sind exportierbar.

Temperaturen teilen sich eine Grad-Celsius-Skala. Bei mehreren Einheiten wird pro Einheit eine eigene Höhenskala verwendet. Mittelwerte sind arithmetische Mittel der vorhandenen Punkte. Binäre Zustände und Startzähler werden ohne Mittelwert dargestellt. Die Darstellung verwendet je nach Zeitraum Minutenfenster bis hin zu Berliner Tagesmitteln. Der Hover nennt die verwendeten Messzeiten und die Anzahl der Messungen. Linien berücksichtigen das jeweilige Abfrageintervall. Größere Ausfälle erscheinen als Lücken.

## Automatische GitHub-Builds

Ein Push auf `main` mit Änderungen in diesem Ordner startet den Workflow **ESP32 Dashboard Firmware**. Der Workflow lässt sich auch manuell im Actions-Tab starten. Das Artefakt des neuesten erfolgreichen Laufs enthält `esp32-dashboard-full.bin` für Flash-Adresse `0x0`, `firmware.bin` für die App-Partition bei `0x10000` und SHA-256-Prüfsummen.

Der öffentliche Build verwendet die leere WLAN-Vorlage. Für Betrieb im eigenen WLAN lokal mit der ignorierten `include/wifi_secrets.h` neu bauen und per USB flashen. Die Pipeline installiert keine Firmware auf dem Gerät.

Für ein Update eines bereits eingerichteten ESP bei unverändertem Board und Partitionslayout die App-Datei `firmware.bin` bei `0x10000` oder den normalen PlatformIO-Upload verwenden. Das vollständige Image bei `0x0` ist für eine passende Erstinstallation bestimmt und kann auch den Bereich gespeicherter Einstellungen überschreiben. Vor Änderungen am Partitionslayout Daten und Einstellungen sichern. Der hier durchgeführte Abschluss-Upload hat ausschließlich die App-Partition aktualisiert.
