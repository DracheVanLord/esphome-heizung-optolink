# Hardware-Firmware 2.2.2 in Betrieb nehmen

Diese Fassung ergänzt die vorhandene Dashboard-Firmware um Optolink KW/VS1, zwei separat angeschlossene DS18B20 und einen optionalen microSD-Kartenleser.

Die zusätzlichen Funktionen beschreibt [Betrieb mit Version 2.1](BETRIEB-2.1.md).

Für Datenanzeige und Jahresdownload siehe [SD-Verlauf und Analyse-JSON](SD-ARCHIV.md).

## Anschlüsse

| Funktion | ESP32-Anschluss |
| --- | --- |
| Optolink-Empfänger | GPIO16 / RX2 |
| Optolink-Sender | GPIO17 / TX2 |
| Warmwasser Zirkulationsrücklauf · DS18B20 DQ | GPIO4 |
| Heizung Rücklauf · DS18B20 DQ | GPIO27 |
| microSD SCK / CLK | GPIO18 |
| microSD MISO / DO | GPIO19 |
| microSD MOSI / DI | GPIO23 |
| microSD CS / SS | GPIO13 |

Beide DS18B20 erhalten VDD an 3V3 und GND an GND. Jede der beiden Datenleitungen erhält ihren eigenen 4,7-kΩ-Widerstand nach 3V3. Pro Datenleitung ist genau ein DS18B20 vorgesehen. GPIO4 ist als Warmwasser Zirkulationsrücklauf benannt, GPIO27 als Heizung Rücklauf. Die Namen stehen zentral in `include/hardware_config.h`. CSV-Kennungen `probe_gpio4` und `probe_gpio27` bleiben zur Zuordnung früherer Dateien stabil.

Beim SFH 309 liegt der Kollektor an GPIO16 und über 10 kΩ an 3V3. Der Emitter liegt an GND. Die IR-LED erhält ihre Anode über 220 Ω an 3V3 und ihre Kathode an GPIO17. Schaltplan und Bauteilmarkierungen vor dem Einschalten prüfen. Die Versorgung des SD-Moduls richtet sich nach dessen Ausführung. Seine Signalpegel müssen zum 3,3-V-ESP32 passen.

## Flashen unter Windows

1. Öffne das lokale Projekt unter `%LOCALAPPDATA%\ESP32-Starter\Heizungsmonitor` in VS Code. Die lokale Datei `include/wifi_secrets.h` enthält die bereits eingetragenen WLAN-Daten.
2. Schließe den ESP32 per USB-Datenkabel an. Klicke in PlatformIO auf **Build** und warte auf **SUCCESS**. Klicke anschließend auf **Upload**.
3. Öffne den seriellen Monitor mit **115200 Baud** und drücke bei Bedarf kurz EN/RST. Dort steht die aktuelle Dashboard-IP. Ein vollständiges Löschen des Flashs ist für dieses Update nicht nötig.
4. Für Änderungen an der Verkabelung USB und alle weiteren Spannungsversorgungen trennen. Danach die Platine anschließen und den ESP32 wieder per USB versorgen.

Für den ersten Test der Temperaturfühler reicht der ESP32 mit USB-Strom. Die Heizung kann dabei noch ausgeschaltet bleiben. Nach ungefähr einer Sekunde sollte die Website je GPIO einen Sensor melden und einen plausiblen Wert anzeigen.

## Test an der Heizung

1. Den Lesekopf am Optolink-Fenster positionieren. Die Regelung muss eingeschaltet sein.
2. Auf der Website unter **Heizung und Fühler · Live** den Optolink-Status beobachten. Gültige Antworten werden mitgezählt. Die erste vollständige Abfrage aller Datenpunkte kann mehrere Minuten dauern.
3. Kessel-, Außen- und Warmwassertemperatur mit der Anzeige der Regelung vergleichen. Noch nicht empfangene und veraltete Werte werden als fehlend angezeigt.
4. Bei fehlenden Synchronisationsbytes Sitz, Ausrichtung und Verdrahtung des Lesekopfs prüfen. Bei wiederholten Zeitüberschreitungen den seriellen Monitor für die betroffenen Adressen ansehen.
5. Ein Heizzyklus bestätigt anschließend, ob Brennerfreigabe, Pumpenzustände und Zähler plausibel reagieren. Die Freigabe zeigt die Anforderung der Regelung. Der tatsächliche Brennerbetrieb lässt sich am Laufzeitzähler abgleichen.

Die Firmware sendet ausschließlich KW-Leseanfragen. Adressen und Formate stammen aus der KW2-Konfiguration des Referenzprojekts. Jede Antwort wird auf Länge und Wertebereich geprüft. Die tatsächliche Zuordnung zur eigenen Regelung muss bei der Inbetriebnahme bestätigt werden.

## microSD und Verlauf

Eine FAT32-formatierte Karte vor dem ESP32-Start einsetzen. Das Dashboard zeigt, ob das Modul erreichbar ist. Bei fehlender Karte funktionieren Optolink, Temperaturfühler und Govee weiter.

Tagesdateien liegen unter `/logs/JJJJ-MM-TT.csv`. Sie enthalten UTC-Zeitstempel, Quelle, Datenpunkt, Wert und Einheit. Die Website bietet einen Download für den ausgewählten UTC-Tag. Optolink-Werte werden bei jeder neuen gültigen Antwort protokolliert, DS18B20- und Govee-Werte ungefähr einmal pro Minute. Vor der ersten Zeitsynchronisation schreibt der Logger in eine separate Startdatei mit Sekunden seit dem Einschalten. Die SD-Karte wird nicht automatisch formatiert.

Der kombinierte Hardwaregraph ergänzt die 512 jüngsten RAM-Messpunkte um die passenden SD-Tagesdateien. Die vollständigen Tagesdateien bleiben auf microSD für den Export verfügbar. Der Govee-Verlauf wird zusätzlich wie bisher im internen Flash gehalten.

## Prüfstand

Die Firmware lässt sich für `esp32dev` kompilieren. Der CI-Test prüft KW-Leseanfragen, negative Temperaturen, unzulässige Sync-Bytes, überlange Antworten und Zeitüberschreitungen. Eine erfolgreiche Kompilierung ersetzt den Vergleich mit den beiden angeschlossenen Fühlern und der echten KW2-Regelung nicht.

Referenzen sind die [KW2-Konfiguration](https://github.com/Sparxx947/esphome-heizung-optolink/blob/main/firmware/heizung-optolink.yaml) und die [KW/VS1-Protokollimplementierung in VitoWiFi](https://github.com/bertmelis/VitoWiFi/tree/edc059a7c3df3de0a5de089ebc1bdbfc19ca6faa/src/VS1).

## Automatischer Starttest

Oben auf der Website steht der Starttest. Standardmäßig werden beide DS18B20, Optolink, das Govee H5179 und die microSD erwartet. Die Erwartungen stehen als \`expect...\` in \`include/hardware_config.h\` und können vor einem Build angepasst werden.

Beim Start werden die Fühler gesucht und eine erste Temperaturwandlung ausgelöst. Genau 85 °C erscheint als Hinweis auf einen möglichen Einschaltwert. Nicht lesbare Fühler, Werte außerhalb des Sensorbereichs und veraltete Werte werden gemeldet. Optolink prüft Antwortlänge, Sync-Bytes und Wertebereiche. Das Govee prüft Temperatur, Feuchte, Batteriestand und Alter des letzten Pakets.

Das Govee erhält 90 Sekunden für ein erstes gültiges Paket. Optolink erhält bis zu drei Minuten für Außen-, Kessel-, Speicher- und Vorlauftemperatur. Bei vorhandener SD-Karte wird eine kleine Testdatei geschrieben, zurückgelesen und entfernt. Zusätzlich werden NTP-Uhrzeit, das interne Dateisystem und freier RAM geprüft.

Der Endpunkt \`/api/diagnostics\` liefert die Ergebnisse. Die Website aktualisiert sie alle zwei Sekunden. Nach Abschluss der Startphase läuft die Überwachung weiter, sodass auch spätere Verbindungs- und Schreibfehler sichtbar werden. An einem ESP32 ohne angeschlossene Platine sind Meldungen für die fehlenden Fühler, die SD-Karte und anschließend Optolink zu erwarten.

## SD-Karte über die Website formatieren

Unter **Wartung → SD-Karte formatieren …** ganz unten auf der Website lässt sich die am ESP32 angeschlossene Karte neu einrichten. Der ESP32 erkennt die Karte zunächst auf Blockebene. Das funktioniert auch, wenn deren bisheriges Dateisystem nicht eingebunden werden kann, etwa bei einer exFAT-formatierten SDXC-Karte.

1. Vorhandene Daten vorher exportieren oder am PC sichern. Alle Dateien auf der eingelegten Karte werden beim Formatieren unzugänglich.
2. Den beim Start im USB-Monitor ausgegebenen Wartungsschlüssel eingeben und zur ausdrücklichen Bestätigung FORMATIEREN eintippen. Anschließend **SD-Karte formatieren …** drücken. Die erste Bestätigung nennt Kartennummer, Rohkapazität und Zieldateisystem.
3. Die erste Rückfrage bestätigen. Danach folgt eine zweite, endgültige Bestätigung. **Abbrechen** in einer der Rückfragen startet keine Formatierung. Jede Bestätigungsstufe gilt 90 Sekunden.
4. Nach der zweiten Bestätigung Stromversorgung und Karte eingesteckt lassen. Die Anzeige meldet die bisher geschriebenen Sektoren. Ein Neuladen der Seite zeigt den laufenden Vorgang wieder an.
5. Nach Abschluss bindet die Firmware die Karte wieder ein, legt `/logs` an und führt den Schreib-/Lesetest erneut aus. Neue Tagesdateien entstehen mit den folgenden gültigen Messpunkten und synchronisierter Uhrzeit.

Der Formatter aus SdFat 2.2.3 erstellt MBR und Dateisystem. Ab 2 GiB Rohkapazität verwendet er FAT32, darunter FAT16. Geeignete 64-/128-GB-SDXC-Karten sind damit grundsätzlich nutzbar. Die konkrete Karte und das SPI-Modul müssen elektrisch funktionieren. FAT32 hat eine maximale Dateigröße von 4 GiB, die täglichen CSV-Dateien bleiben normalerweise weit darunter. Die Formatierung ist kein sicheres Überschreiben aller alten Dateiinhalte.

SD-Schreibzugriffe und CSV-Downloads pausieren währenddessen. Ein Hintergrundtask lässt den Webserver und die Messwerterfassung weiterlaufen. Einmalige Zufallstickets, zwei getrennte Bestätigungsstufen, Prüfung der Kartenkennung direkt vor dem ersten Schreibzugriff ein eigener HTTP-Header, der Besitzer-Schlüssel und die serverseitig geprüfte Eingabe FORMATIEREN schützen gegen versehentliche Wiederholung und fremde Formularaufrufe. Es gibt keine automatische Formatierung beim Start. CI baut und prüft die Funktion, hat aber keinen Zugriff auf die Karte.

## Live-Daten über WebSocket

Beim WebSocket-Empfang wird die Lesegrenze ausdrücklich auf `Stream`-Ebene in Millisekunden gesetzt. So wird vermieden, dass Arduino 2.0.17 den Millisekundenwert als Sekunden interpretiert. Der Gerätetest schickt dafür auch einen absichtlich unvollständigen WebSocket-Header und prüft parallel die Erreichbarkeit.

Browser erhalten die eingebettete Website Gzip-komprimiert. PlatformIO erzeugt die komprimierte Fassung vor dem Build automatisch aus `src/dashboard.h`; dafür ist nur die ohnehin verwendete Python-Standardbibliothek nötig. Clients ohne Gzip-Unterstützung erhalten weiterhin das ursprüngliche HTML. Es werden keine externen Webseiten oder Dateien nachgeladen.

HTTP- und WebSocket-Ausgaben verwenden nichtblockierende Socket-Schreibzugriffe mit festen Grenzen je Schreibaufruf: 1000 ms für HTTP und 250 ms für WebSocket. Die längere HTTP-Grenze lässt bei schwachem WLAN auch größere Verlaufsantworten zu. Ein Browser, der keine Daten mehr abnimmt, wird bei einer unvollständigen Ausgabe getrennt. Die Website verbindet sich anschließend erneut. Die langen internen Schreibversuche der Arduino-Netzwerkbibliothek werden damit umgangen. Große HTML-Antworten haben zusätzlich eine Gesamtgrenze von fünf Sekunden. Verlaufsantworten werden mit berechneter Länge übertragen; CSV-Downloads werden in kleinen Blöcken gelesen.

Die Bluetooth-Suche verwendet ein Fenster von 25 ms bei 100 ms Intervall, damit mehr Funkzeit für das lokale Dashboard verfügbar bleibt. `/api/status` ergänzt die Laufzeit um `resetReason` (ESP-IDF-Neustartgrund), `maxLoopPauseMs` (größte Pause zwischen zwei Schleifendurchläufen) und `networkWriteAborts` (abgebrochene Schreibaufrufe). Das USB-Protokoll nennt den Neustartgrund beim Start und meldet alle 15 Sekunden Laufzeit, freien Speicher und WLAN-Zustand. Diese Werte dienen zur Diagnose; einzelne Netzwerkabbrüche beweisen keinen Neustart.

`tests/network_write.cpp` prüft dauerhaften Rückstau, Teilübertragungen, Fehler und den Überlauf der Laufzeituhr. Der optionale Gerätetest `python tests/network_device.py 192.168.178.90` prüft die Erreichbarkeit bei einem absichtlich nicht lesenden HTTP- und WebSocket-Client. Er formatiert nichts und verändert keine Konfiguration.

Das Dashboard öffnet selbstständig eine lokale WebSocket-Verbindung zu `ws://ESP-IP:81/`. Neue Messwerte werden innerhalb des nächsten Prüftakts von ungefähr einer halben Sekunde an bis zu drei Browser gleichzeitig geschickt. Die tatsächlichen Abstände gültiger Messungen bestimmen weiterhin Thermometer, Fühler und Optolink-Abfrage. Bereits neu aufgezeichnete Diagrammpunkte werden mitgeschickt. Alle 30 Sekunden gleicht der Browser den Verlauf zusätzlich per HTTP ab.

Das Badge **LIVE · WEBSOCKET** zeigt eine aktive Verbindung. Nach Unterbrechungen verbindet sich der Browser mit wachsenden Abständen bis maximal 15 Sekunden neu. Bis dahin stehen die bisherigen HTTP-Abfragen als Rückfall bereit. Falls der verwendete Netzwerkzugang Port 81 sperrt, funktioniert die Website weiterhin mit diesen Abfragen. Der Kanal überträgt ausschließlich Daten, über ihn lässt sich weder formatieren noch die Heizung steuern.

## Oberfläche und Prüfungen dieser Erweiterung

Die Messwertkarten halten Zahl und Einheit zusammen. Fehlende Messwerte erscheinen als Strich mit einer kleinen Statuszeile. Die farbigen Kurvenfelder zeigen die echten Datenpunkte. Die Farben bleiben auch beim Abwählen anderer Kurven stabil. Zeitraum, Auswahl und geöffnete Status-/Hardwarebereiche werden lokal im Browser behalten. Die Website und Firmware enthalten ausschließlich echte Messdaten. Bei fehlenden Messungen bleibt der Verlauf leer.

CI prüft die JavaScript-Syntax, Abbruch in jeder der zwei Rückfragen, deren Reihenfolge, Anfragefehler und den Bestätigungsschutz einschließlich Ablauf und Wiederverwendung. Der Firmware-Build prüft die Einbindung beider Bibliotheken. Eine Formatierung auf einer echten Karte und Tests mit angeschlossener Heizung müssen separat durchgeführt werden. Die Prüfungen am Entwicklungsgerät löschen keine SD-Daten.

## SD-Kartenkommunikation eingrenzen

**Speicher & Export → SD-Karte prüfen** startet einen Hintergrundtest. Falls beim Start keine Karte eingebunden werden kann, läuft dieser Test einmal automatisch. Er liest Kartenkennung (CID), Kapazität (CSD), Sektor 0 und gegebenenfalls den Anfang der ersten MBR-Partition. Die Testerkennung unterscheidet FAT16, FAT32 und exFAT anhand der vorhandenen Bootsektorkennung. Unbekannte Layouts werden als unbekannt gemeldet.

Die SdFat-Initialisierung verwendet 100 kHz. Drei unabhängige Versuche prüfen anschließend 400 kHz, 1 MHz und 4 MHz Datentakt. Bei einem Fehler in der Initialisierung wurde der geplante Datentakt noch nicht erreicht. Die Website nennt die Fehlerstufe, den SdFat-Fehlernamen, Fehlercode und das Antwortbyte. `CMD0` bedeutet, dass schon der SPI-Reset nicht korrekt beantwortet wurde. Ein Fehler beim Lesen von Sektor 0 oder der Partition bedeutet dagegen, dass bereits vorherige Schritte funktioniert haben. Ein einzelnes Antwortbyte beweist noch keine konkrete defekte Leitung.

Der Test formatiert nicht und führt keine Sektorschreibzugriffe aus. Anschließend wird die normale Protokollierung wieder freigegeben. Ein dabei neu erkanntes Dateisystem benötigt nach einem Neustart noch den normalen Schreib-/Lesetest. Bestehende Formatierbestätigungen werden beim Start eines Diagnosetests ungültig. Die Endpunkte sind `POST /api/sd/diagnose` zum Starten und `GET /api/sd/diagnose` für den aktuellen Status.
