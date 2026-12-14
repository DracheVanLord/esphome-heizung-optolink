# SD und I/O im lokalen Heizungsmonitor

## WLAN-Nachtest mit 2.6.5

Unter 2.6.4 zeigte die serielle Diagnose bei ausbleibendem Gerätestatus nach 240 Sekunden die Adresse 0.0.0.0, keinen TCP-Listener und weiterhin fehlerfreie SD-Erfassung. Die Ursache des Adressverlustes ist offen. Die unten beschriebene Wiederverbindung wurde in 2.6.5 angepasst.

Bei fehlender WLAN-Verbindung oder IP-Adresse initialisiert die Firmware die Station nach 30 Sekunden neu. Bei weiterem Ausfall steigen die Abstände auf 60, 120 und maximal 240 Sekunden. Der erneute Start erfolgt zeitgesteuert, ohne Warteschleife. Nach erfolgreicher Adressvergabe kündigt der ESP seine Adresse im LAN an. Bei Sendefehlern und zweimal erfolgloser Prüfung eines zuvor erreichbaren Routers ist nach zwei Minuten eine weitere Wiederherstellung möglich. Einzelne fehlende Ping-Antworten allein lösen keine Trennung aus.

Gerätetest mit SD und Govee, ohne angeschlossene Heizungsregelung. Über USB wurde nach 39 Sekunden einmal HM-NET RECONNECT ausgelöst. Die nächste Prüfung nach rund 43 Sekunden lieferte gültigen Status und alle acht Diagnoseeinträge. Die Laufzeit stieg weiter. Bei 53,5 Sekunden trat parallel zum WebSocket-Test ein TCP-Reset auf. Die n�chste HTTP-Pr�fung war erfolgreich. WebSocket lieferte vor und nach dem Test Live- und Diagnosedaten. Anschließend stimmten in fünf Abrufen alle 1.392 Kesseltemperaturpunkte des Berliner 02.12. mit der Referenz überein. Das prüft den Neustart der WLAN-Schnittstelle. Ein dauerhafter Ausfall der Adressvergabe wurde nicht künstlich erzeugt.

## Zweite Messreihe vom 14.12.2026 · 2.6.4

Das 100×-Ziel bezieht sich auf den funktionierenden Abschnittsabruf von 2.4.0 mit 146.883,45 ms für den 02.12. Die Zielzeit beträgt 1.468,8345 ms. Die ursprünglich abgebrochenen Einzelübertragungen haben keine Laufzeit für einen vollständigen Download. Deshalb sind dafür keine Faktoren definiert. Zusätzlich zeigt die Tabelle die Änderung seit 2.6.0.

### Messwerte 2.6.4

| Abruf | gültig | Median | p95 | Faktor zum Abschnittsabruf 2.4.0 | Faktor zu 2.6.0 |
|---|---:|---:|---:|---:|---:|
| 02.12. UTC, Kesseltemperatur | 5/5 | 910,44 ms | 7.130,66 ms | 161,3× | 2,93× |
| 02.12. Berlin, Kesseltemperatur | 5/5 | 969,04 ms | 1.115,80 ms | – | – |
| 02.12. UTC, CSV mit fertigem Paket | 7/7 | 771,30 ms | 923,84 ms | 190,4× | 10,80× |
| 02.12. UTC, CSV mit erstmaliger Erstellung | 1/1 | 7.754,14 ms | – | 18,9× | 1,07× |
| 13.12. UTC, CSV mit fertigem Paket | 5/5 | 924,65 ms | 4.568,04 ms | – | – |

Die Faktoren vergleichen mit dem alten Transport der gesamten Datei beziehungsweise mit 2.6.0 (2.665,63 ms für den Verlauf, 8.332,05 ms für die CSV). Bei diesen kleinen Stichproben entspricht p95 dem Maximum. Der erste UTC-Verlauf brauchte acht Anfragen inklusive Wiederholungen, sonst genügten sechs statt zuvor sechzehn. Die Stundenansicht lag in dieser Reihe bei rund 445 ms statt zuvor 378 ms. Auch der ungefilterte Abruf aller 22.405 Indexzeilen brauchte mit einem Timeout und Wiederholung 15,76 s.

Für den 02.12. benötigte der ESP 6.724 ms zum Packen auf 93.267 Byte. Für den 13.12. waren es automatisch im Hintergrund 6.400 ms für 1.868.403 auf 115.541 Byte. Der erste Kontrollabruf dieses bereits fertigen Pakets dauerte 1.020,92 ms und ist wie bei der anderen CSV getrennt von den Wiederholungen ausgewiesen. Alle acht Abrufe vom 02.12. und sechs vom 13.12. ergaben bytegenau das Original.

### Was der schnellere Weg voraussetzt

Für eine einzelne ausgewählte Messreihe kann der Server bis zu 32.768 Indexzeilen pro HTTP-Antwort durchlaufen. Davon sendet er nur die gewählten Punkte in gebündelten Blöcken. Der PC prüft für den UTC-Tag alle 1.393 Kesseltemperaturwerte der Referenz und für den Berliner Tag 1.392 Werte über zwei Dateien. Die PC-Zeit umfasst die echten Dashboard-Funktionen für Tagesliste, Zählersummen, Versionsabfragen, Transfer und Einlesen der Messpunkte in JavaScript. Keine Canvas-Zeit. Leerer JS-Cache, vorbereiteter SD-Index, lokales WLAN, neue Verbindung je Anfrage. Der Vergleich zur alten Tagesdatei bezieht sich auf denselben UTC-Tag. Für den Berliner Tag gibt es keine exakt passende alte Zweidateimessung.

Der CSV-Link der Website fordert für abgeschlossene UTC-Tage ein verlustfrei gepacktes Abbild an. Die Original-CSV bleibt die Quelle. Bei identischer Reihe überträgt der ESP Zeitdifferenzen und die geänderten Bytes der Zeile. Für bis zu 112 Zeitprogramm-Einträge gibt es einen getrennten Speicher für wiederkehrende Zeilen. Unbekannte Formate können als unveränderte Bytes durchgereicht werden. Die Website stellt die CSV wieder her und prüft Größe und CRC32 vor dem Speichern. Der Test vergleicht zusätzlich SHA-256 und jedes Byte mit der Referenzdatei. Die Laufzeit endet nach der Rekonstruktion einschließlich CRC32 vor dem Schreiben auf den PC.

- Die Firmware prüft frühestens 75 Sekunden nach dem Start und zwei Minuten nach dem UTC-Tageswechsel, ob sie den Vortag bei freier SD-Karte, leerer Schreibwarteschlange und ausreichendem Arbeitsspeicher vorbereiten kann. Der Job läuft blockweise im Hauptprogramm. Er ist zeitlich begrenzt. Auf Anforderung können andere abgeschlossene Tage vorbereitet werden. Vor Veröffentlichung wird die temporäre Datei geschlossen und die Länge geprüft. Ein fertiges Paket liegt unter /logs/.view-v1 mit Endung .p3. Die ältere .p1- oder .p2-Kopie eines Testlaufs wird ignoriert. Keine Änderung der Quelle.
- Gültig für 64 KiB bis 16 MiB pro Tagesdatei, mit mindestens 64 MiB freiem Platz für neue Pakete. Auf der Karte wächst der Platzbedarf pro vorbereiteten Tag. Dateiname, FAT-Zeit und Länge identifizieren die Quelle. Manuelle Änderungen bei gleicher Länge und gleichem FAT-Zeitstempel sind damit nicht zuverlässig erkennbar. CRC32 erkennt Übertragungsfehler, bietet aber keine kryptografische Authentizität.
- Bei einer belegten Karte oder unterbrochener Übertragung versucht die Website den Abruf begrenzt erneut. Für aktuelle Tage, zu kleine oder zu große Dateien und als Rückfall bleibt die direkte CSV mit HTTP-Range verfügbar. Der direkte Rohdatenlink ohne packed=1 liefert weiterhin unkomprimierte Daten. Die 100×-Aussage gilt nicht für diesen Pfad. Der JSON- und Zeitraumsexport nutzt bereits vorbereitete Pakete, muss jedoch auch Startdateien, Zeitanker und Einstellungen berücksichtigen.
- In einer Zwischenversion entstand einmal eine ungültige Acht-Byte-Datei. Der korrigierte Job setzt und prüft die Quellgröße und akzeptiert keine leeren Ergebnisse. Bei einem WLAN-Ausfall blieb der ESP angemeldet, die USB-Diagnose erhielt 0 von 3 Antworten vom Router, nach WLAN-Neuverbindung 3 von 3. Die Firmware prüft den zuvor erreichbaren Router bei I/O- oder Sendefehlern. Erst nach zwei erfolglosen Prüfrunden und außerhalb eines Exports oder einer Wartung kann sie eine WLAN-Neuverbindung anfordern. Nach einer automatischen Wiederherstellung gilt eine Sperre von zwei Minuten und es muss wieder eine erfolgreiche Referenzmessung geben. Kein Neustart des ESP. Ein vollständiger Ausfall wurde nicht absichtlich provoziert.

### Untergrenzen und offene Punkte

Für weitere 100× gegenüber 2.6.0 müsste der Verlauf unter 26,66 ms liegen. Der aktuelle Filter liest am 02.12. vor der Auswahl 22.405 × 12 = 268.860 Byte. Ohne RAM-Treffer brauchen diese bei 20 MHz mindestens 107,544 ms. Der aktuelle vollständige Indexdurchlauf kann dieses zweite Ziel folglich nicht erreichen. Ein separater Index je Messreihe würde diesen Beweis außer Kraft setzen. Für die CSV wären es 83,32 ms. Das ist bei kalter Erzeugung aus dem Original bereits durch das Lesen ausgeschlossen, für ein fertiges Paket allein durch die SPI-Rate jedoch nicht.

Der JSON-Analyseexport für den 02.12. benötigte in einem Lauf 30,66 s bei 134 Anfragen. Alle 25.284 datierten Tageszeilen stimmten, 39 Startzeilen blieben getrennt ohne Zeitzuordnung. Kein Geschwindigkeitsgewinn gegenüber dem früheren Einzelversuch. Beim anschließenden Govee-CSV-Export scheiterte ein Verbindungsaufbau. In der fünfminütigen USB-Beobachtung lief die Erfassung weiter. Nach zwei erfolglosen Routertests startete die automatische Neuverbindung, auch der nächste Test erhielt 0/3 Antworten. Erst nach einer weiteren, per USB angeforderten WLAN-Neuverbindung war die API wieder erreichbar. Die Diagnose meldete null SD-Fehler und null verworfene Einträge. Die Ursache des Netzwerkausfalls bleibt offen.

Bei 20 MHz benötigt allein der Transfer von 93.267 gepackten Bytes über eine einzelne MISO-Leitung mindestens 37,307 ms. Für die 1.331.168 unkomprimierten Bytes sind es 532,467 ms. Der Beweis über die Zahl der nötigen Takte steht unten. Die Zahlen sind bedingte mathematische Untergrenzen, kein Beleg dafür, dass weitere Optimierungen zwecklos sind. Insbesondere ist für erstmaliges Packen, erstmalige Indexerstellung und WLAN kein exakter praktischer Grenzwert nachgewiesen. Langzeittest mit aktiver Optolink-Regelung und Test bei schwachem Empfang stehen weiter aus.

### Zusätzliche Tests aus Heizungsmonitor

Nach Wiederherstellung der Verbindung war der Govee-CSV-Export vom 01.12. ohne vorbereitetes Paket in 21,66 s mit 144 Anfragen erfolgreich. Alle 3.990 datierten Govee-Zeilen stimmten, 22 weitere Startzeilen hatten keine gesicherte Zeit.

```text
g++ -std=c++17 -Wall -Wextra -Werror -O2 -UNDEBUG -I src tests/io_pack.cpp -o io-pack
node tests/io_pack.mjs ./io-pack ../privat/2026-12-02.csv 2026-12-02
node tests/io_pack_device.mjs HOST 2026-12-02 ../privat/2026-12-02.csv 7
node tests/io_pack_device.mjs HOST 2026-12-13 - 3
node tests/io_chart_device.mjs HOST 2026-12-02 ../privat/2026-12-02.csv 0x0802 ../privat/2026-12-01.csv
```

Der erste Packaufruf wird separat ausgewiesen. Nur bei prep=true enthält er die Erstellung. Die Variante mit Bindestrich liest das Tagesoriginal vom Gerät und verlangt ein bereits vorhandenes Paket. Die Firmware erzeugt bei dieser Variante durch den Abruf keine neue Kopie. Die CI prüft die Komprimierung mit synthetischen Daten, wechselnden Zeitprogrammen, Sonderzeichen, unvollständigen Zeilen und absichtlich beschädigten Paketen.

---

## Frühere Messreihe

Messstand 14.12.2026 · ESP32 · Arduino-ESP32 2.0.17 · Anwendung 2.6.0 · Arbeitszweig, keine Dauerfreigabe.

## Was verglichen wurde

Ausgangspunkt ist das tatsächlich installierte 2.4.0 (e719c57), nicht der zwischenzeitliche Entwicklungsstand 2.5.12. Die alte Verlaufsansicht las bei leerem Browsercache die CSV des gesamten benötigten UTC-Tags in 8.192-Byte-Anfragen mit je 10 ms Pause. Sie zerlegte Zeilen im Browser. Direkte Downloads übertrugen die Datei in einer Antwort. Alle drei direkten Versuche für den großen Tag brachen nach 31.871, 28.415 bzw. 161.919 Byte ab. Dieser Pfad hat keine gültige alte Gesamtlaufzeit. Der funktionierende Abschnittsweg benötigte 132,406 / 146,883 / 251,720 s für denselben vollständigen Inhalt.

Verglichen wurden abgeschlossene Tage auf derselben Karte im selben lokalen Netz, UTC 27.11. mit 31.307 B und UTC 02.12. mit 1.331.168 B. Der PC misst mit perf_counter ab vor dem Verbindungsaufbau bis zum ersten Nutzbyte bzw. letzten Byte, pro Aufruf eine Verbindung. Der Abschnittsweg schließt die Größenanfrage und Wiederholungen ein. Nur vollständige Antworten mit korrektem SHA-256 zählen als Erfolge. Das Originalarchiv bleibt privat. Keine Korrektur um die schwankende WLAN-Latenz. Die kleine Stichprobe erlaubt keine Langzeitprognose. Bei n kleiner als 20 ist das empirische p95 nach Nearest Rank hier das Maximum.

## Architektur und Änderungen

- CSV bleibt das dauerhaft lesbare Original. Kein Umformatieren, keine Migration. Der Entwicklungszweig enthielt schon binäre Tagesansichten unter .view-v1 mit 12-Byte-Punkten, Stundenpositionen und Teilstatistiken. Ihre Signatur wird erst nach Abschluss gültig. Ein fehlender Index kostet einmalig Zeit. Tagesgröße und Zeitanker identifizieren die Version, nicht eine kryptografische Prüfsumme. Änderungen gleicher Länge von außen sind nicht abgedeckt.
- Die Dateiliste verwendet FAT-Verzeichniseinträge mit Größen statt jede Datei für die Größe zu öffnen. Abgeschlossene Tage nutzen die Liste, aktuelle Tage erhalten frische Größen. Für ein bereits begonnenes Lesen bleibt ein passender Index bei reiner Verlängerung der Quelle nutzbar. Vorgänge mit geänderter Version werden nicht vermischt.
- Archivabfragen lesen zusammenhängende Stundenstatistiken je Messgröße. Kurze Zeitfenster nutzen Stundenpositionen und bis zu 2.048 Zeilen pro Block, serverseitig nach Schlüsseln ausgewählt. Ab mehr als sieben Tagen kommen Stundenstatistiken, bei mehr als 30 Tagen für geeignete Messwerte Tagesabschnitte für Berliner Tagesgrenzen. Summen und Anzahlen erhalten die Gewichtung, Min/Max die Spitzen. Schaltflanken, Zählerrücksetzungen und Randstunden brauchen gesonderte Daten. Reines LTTB oder ein Mittelwert allein würde kurze Schaltfolgen nicht garantieren. Ein Zoom auf ein kürzeres Zeitfenster nutzt wieder die feinere Ebene.
- Während der Aufbereitung liest eine Fortschrittsanfrage die atomaren Zähler. Der Worker wartet bei kurz knappem Speicher bis zu drei Sekunden außerhalb der SD-Sperre. Der Quellhandle wird vor dem Lesen von Startdateien freigegeben. Fortlaufende Indexausgaben vermeiden redundante Positionierungen. Die Anzeige zeichnet lange Reihen seltener neu.
- Direkter Rohdownload mit Content-Length, einem 4-KiB-Puffer, nicht blockierendem Socket und einem Schritt je Hauptschleife. Kein Dateipuffer in Dateigröße. Ein Stream gleichzeitig, weitere Downloads erhalten 503 mit Retry-After. Bei acht Sekunden ohne Sendefortschritt räumt der ESP auf. HTTP-Einzelbereiche unterstützen 206, 416, Endstücke und offene Bereiche. Bei If-Range ohne Validator wird vollständig geliefert. Nur unveränderte Dateien fortsetzen. Die Schreibaufgabe läuft getrennt und schließt Messungen weiterhin zeitnah ab.
- Die Website bietet Tagesoriginale sowie JSON mit Einstellungen oder CSV-Messwerte für Zeitraum, Gesamtarchiv und Quelle. Die Liste vorhandener Dateien ersetzt tagweises Suchen über Lücken. Bis zu 128 KiB pro Teilabruf, abbrechbar mit Fortschritt. UTC, Startdatei und rekonstruierte oder unbekannte Zeit bleiben unterscheidbar. Die JSON-Datei dokumentiert Einstellungen als Beobachtungen. Ohne sicheren Browser-Dateizugriff sammelt der Browser Blob-Teile bis zum Speichern. Der PC-Speicher kann beim Gesamtexport begrenzen.
- Unter „Speicher & Export“ lädt die Diagnose nur beim Öffnen oder Aktualisieren. /api/io liefert u.a. Lese-, Öffnungs- und Suchzeiten in µs, CSV-Schreibdauer, Füllstände, Fehler, aktive Streams und Heap. Gezählt werden instrumentierte Zugriffe seit Start, keine eindeutigen Dateien. Die Browserzeit umfasst die Vorbereitung bis zum letzten Zeichnen. 32-Bit-Zähler können überlaufen. Die längste Schleifenpause ist kein Nachweis lückenloser Sensorabfragen.

## Messung ohne WLAN-Übertragung und bedingte Untergrenze

Vor Beginn des Schreibens liest der ESP dieselbe vorhandene Datei zweimal je Stufe. Pro Durchlauf 8 × 4096 B sequenziell und drei verteilte 4096-B-Blöcke einschließlich Suchzeit. Größe und CRC32 der Stichprobe müssen mit der Referenz übereinstimmen. Erste fehlerhafte Stufe beendet die Steigerung. Zusätzlich läuft der Schreib-/Lesetest mit einer eigenen temporären Markierung. Das prüft Stichproben, nicht alle Sektoren oder die dauerhafte Signalqualität.

| SPI Soll | Öffnen µs | sequenziell B/s | Seek + 4096 B µs | CRC |
|---|---:|---:|---:|---|
| 1 MHz | 29.398 | 119.028 | 62.516 | gleich |
| 4 MHz | 10.154 | 437.536 | 17.432 | gleich |
| 10 MHz | 6.347 | 941.218 | 8.588 | gleich |
| 20 MHz | 5.056 | 1.530.320 | 5.434 | gleich |

**Beweis unter angegebenen Voraussetzungen.** Müssen N unveränderte, nicht zwischengespeicherte Nutzbytes über den einzelnen MISO-Draht im verwendeten SPI-Modus zum ESP, sind mindestens 8N Datentakte nötig. Bei höchstens f Takten je Sekunde gilt t ≥ 8N/f. Überlappung mit HTTP kann diese Takte nicht einsparen. Protokoll, Sektoraufrundung und Wartezeiten erhöhen den Bedarf. Der verwendete Arduino-SD-Treiber begrenzt die SPISettings in libraries/SD/src/sd_diskio.cpp auf 25.000.000 Hz. Die Anwendung fordert höchstens 20 MHz an. Das sind rechnerische Grenzen für diese Konfiguration, keine Oszilloskopmessung.

- 31.307 B erfordern mindestens 12,523 ms bei 20 MHz und 10,018 ms selbst bei 25 MHz. 695,58 ms / 100 = 6,956 ms. Ein kalter, vollständiger Abruf dieser CSV kann unter diesen Bedingungen keine 100× erreichen.
- 1.331.168 B benötigen mindestens 532,467 ms bei 20 MHz, 425,974 ms bei 25 MHz. Das Ziel von 1.468,835 ms gegenüber dem Abschnittsweg ist damit **nicht** widerlegt. Bei der beobachteten sequenziellen Rate entspräche derselbe Umfang rechnerisch rund 870 ms allein für Nutzdaten. Diese Hochrechnung ist keine Untergrenze.
- Schon bei idealer Übertragung kann die reine SPI-Lesestufe mit diesem Treiber gegenüber 119.028 B/s höchstens 3.125.000 / 119.028 ≈ 26,25× erreichen. Gemessen wurden 12,86×. Für Dateiöffnungen, TCP, Aggregation und Schreiben fehlt ein Beweis für eine feste praktische Grenze. Weniger gelesene Bytes, RAM-Treffer, Kompression auf der Karte oder ein anderer Bus ändern die Voraussetzungen. Vierbit-SDMMC benötigt eine andere Verdrahtung. DMA, andere Treiber und ein breiterer Bus wurden nicht gemessen.

## Vergleich am Gerät

Median erfolgreicher Läufe. Für den Vergleich mit dem früheren Abschnittsweg ist dessen gemessene Zeit der Transportanteil des alten Algorithmus. Die neue Messung für Kurven umfasst bereits die Aufbereitung im PC, aber kein Canvas, keine WebSocket-Livewerte und keinen Seitenstart. Ein Verhältnis dieser Teilstrecken ist keine Beschleunigung der ganzen Website.

| Operation | Vorher | Nachher | Beschleunigungsfaktor | Technische Untergrenze | Status |
|---|---:|---:|---:|---|---|
| Kesseltemperatur, 23–24 UTC am 02.12., leerer Client, Tagesindex vorhanden | 146.883 ms Abschnittsweg | 378 ms | 389× gegenüber altem Datentransport | offen | 59 Punkte geprüft, Ziel 250 ms verfehlt |
| Kesseltemperatur, ganzer UTC-Tag, gleicher Aufbau | 146.883 ms Abschnittsweg | 2.666 ms | 55,1× | offen | 1.393 Punkte geprüft, Ziel 500 ms verfehlt |
| Vollständige große CSV, früher Abschnitte, jetzt Stream | 146.883 ms | 8.332 ms | 17,63× | 532,47 ms kalt bei 20 MHz | 3/3 bzw. 5/5 korrekt |
| Große CSV direkt, identische URL | 0/3 vollständig | 5/5 vollständig | nicht definiert | wie oben | erstes Nutzbyte nach 101 ms im Median |
| Kleine CSV direkt | 695,58 ms | 245,37 ms | 2,83× | 12,52 ms kalt bei 20 MHz | 4/5 bzw. 5/5 korrekt |
| Große Tagesdatei finden, Datum und Größe per HTTP | 381,25 ms | 45,50 ms | 8,38× | offen | Median unter 50 ms, p95 87,18 ms |
| Erste 4 KiB der großen Datei per HTTP | 631,60 ms | 105,18 ms | 6,01× | 1,64 ms kalt bei 20 MHz | 3/3 bzw. 5/5 |
| 4 KiB ab Byte 1.000.000 per HTTP | 617,60 ms | 103,68 ms | 5,96× | 1,64 ms kalt bei 20 MHz | 3/3 bzw. 5/5 |
| Nur sequenzieller SD-Leseversuch beim Start | 119.028 B/s bei 1 MHz | 1.530.320 B/s bei 20 MHz | 12,86× | maximal 2.500.000 B/s bei 20 MHz | zwei Durchgänge je Takt in derselben Firmware |

[HTTP-Einzelwerte](Heizungsmonitor/tests/io_http_results.csv) enthalten keine Messreihen der Anlage. Große Datei nachher 7.981–15.890 ms, p95 15.890 ms. Kleine Datei nachher 241–337 ms. Vier aufeinanderfolgende Messintervalle mit jeweils zwei Ausschnitten und dem großen Stream ergaben 1.339.360 gelesene B in 1.608–1.616 ms reiner Lesezeit und rund 52 ms Öffnungszeit. Die Differenz zur Gesamtdauer enthält TCP, Empfänger, WLAN, Schleifen und Wartezeiten. Sie lässt sich nicht einer einzelnen Komponente zuschreiben. Der erste Zwischenstand bei 1 MHz benötigte 19,661 s direkt und 140,014 s in Abschnitten (je n=1). Weitere Softwareoptimierung ist möglich.

### Kalter Index und warmer Index

- Ohne fertigen Tagesindex am 13.12. dauerte der Aufbau 16,781 s für 1.868.403 B, inklusive Abfrageintervall bis zur ersten 200-Antwort 18,859 s. Am 14.12. waren es 13,294 bzw. 14,145 s für 1.383.406 B. Je ein Lauf. 26.889 und 19.844 Indexzeilen. Die Verzeichnis-/Zeitankerphase dauerte zuletzt 5,649 s bei 18 Tagen und 81 zugeordneten Startdateien. Betriebssystem- und Kartencontroller-Caches wurden nicht geleert.
- Mit fertigem Index, aber leerem JavaScript-Cache, rief der originale Diagrammcode unter Node die Tagesliste, Summen, Metadaten und gewählten Punkte am ESP ab. Fünf Durchläufe. Stunde 306 / 378 / 537 ms (Minimum / Median / p95, 4 Anfragen), Tag 2.661 / 2.666 / 2.775 ms (16 Anfragen). Unmittelbare identische Wiederholung im selben Kontext ohne neue HTTP-Anfrage 0,094 bzw. 0,126 ms im Median. Das misst nur die Wiederverwendung des bestehenden Ergebnisses.
- Nur Metadaten plus ausgewählte Rohpunkte der Stunde ohne Summen oder Liste 197 / 234 / 308 ms. Metadaten und vorberechnete Tagesstatistik mit geprüftem gewichteten Mittel 185 / 205 / 211 ms. Je sieben Durchläufe. Die Tagesstatistik ist nicht die vollständige 24-Stunden-Rohkurve.
- 44.941 indexierbare Werte am 01./02.12. mit den CSV-Kopien verglichen. Auch die Berliner Zählerdifferenzen, Anzahlen, Minima, Maxima und Stundenmittel stimmten. Der unselektierte Binärabruf aller Indexzeilen dauerte 3,526 bzw. 3,177 s. Nicht indexierte Werte wie Kalibrierungen bleiben im Original und im Analyseexport.
- Originaler Exportcode in Node am echten Gerät, je ein Lauf. JSON für den 02.12. in 24,165 s mit 140 Anfragen und 25.284 geprüften Tageszeilen. Govee-CSV in 20,383 s mit 139 Anfragen und 3.888 geprüften Tageszeilen. Zusätzlich 39 bzw. 22 zeitlich nicht zuordenbare Startzeilen, getrennt gekennzeichnet. Die Quellenauswahl erfolgt am Client. Zu viele Anfragen für Zeitanker und Startdateien bleiben der nächste Engpass.
- Wiederaufnahme, Endstück, 416, absichtlicher Verbindungsabbruch und paralleler Statusabruf bestanden. Ein abgebrochener Stream zählt als I/O-Fehler. WebSocket-Live- und Diagnoseframes, aufgeteilte Webanwendung und historischer Zugriff ohne aktuellen Kesselkontakt geprüft. Während der Abrufserie stieg der Schreibzähler weiter. Beim Kontrollabruf keine verworfenen Warteschlangeneinträge und keine gemeldeten SD-Schreibfehler. Der minimale freie interne Heap fiel aber auf 2.336 B. Die gemessene maximale Erfassungspause lag beim Abruf bei 242 ms. Das ist nur ein Belastungsstichpunkt.

### Fehler und Grenzen

Eine Zwischenfassung mit einem großen lokalen FAT-Dateiobjekt löste wiederholt einen Stacküberlauf im Archivtask aus. Dieser Versuch wurde zurückgenommen. Ein späterer Test meldete explizit einen Brownout beim dritten von fünf großen Downloads. Während der Neustarts sind Aufzeichnungslücken möglich. Die Ursache des Spannungsabfalls ist nicht isoliert. Die endgültige Testfassung begrenzt bei gutem Empfang über −60 dBm und mindestens 64 KiB Transfer die WLAN-Sendeleistung vorübergehend auf höchstens 13 dBm und fordert beim Abschluss den bisherigen Wert wieder an. Der Unterspannungsschutz bleibt aktiv. Fünf folgende vollständige Downloads beweisen keine dauerhafte Stabilität.

Ausstehend bleiben Langzeitbetrieb mit stabil gemessener Versorgung, physische Optolink-Abfragen und angeschlossene Rohrfühler unter Last, die echte 7-/30-/365-Tage-Ansicht im Browser, vollständiger mehrjähriger Export, Stromausfalltest auf Kopie und isolierte Zeiten für Mutex, TCP-Wartezeit und Canvas. Kein Nachweis einer allgemeinen Leistungsgrenze. Die derzeitige Tagesliste und Zeitanker belegen RAM proportional zur Zahl der Einträge. Sehr große Archive benötigen eine weitere Stufe mit paginierter Verzeichnisverwaltung und gebündelten Antworten.

## Synthetischer Vergleich und Reproduktion

[Einzelreihen mit Minimum, Median, p95 und Maximum](Heizungsmonitor/tests/io_scale_results.csv). Der PC-Test erzeugt zwei temporäre Dateien mit 730 Tagen. Er vergleicht für Bestände von 1, 7, 30, 90, 365 und 730 Tagen passende Zeitfenster ab einer Stunde. Der Firmwareparser liest relative CSV-Zeitstempel. Die Alternative verwendet vorberechnete Stundenwerte und zwei exakte Schaltflanken je Stunde. Geprüft werden u.a. Summe, Anzahl, Extrema, erster und letzter Wert, Zählerdeltas und Schaltfolgen. Jede zweite Stunde fehlt absichtlich ein Temperaturwert. Je neun Läufe mit leerem Ergebniscache bzw. Kopie der vorherigen Antwort. Der PC-Dateicache kann warm sein. Das Testlayout ist vereinfacht und der Indexaufbau nicht mitgemessen. Für zwei Jahre 141,70 ms gegen 1,097 ms, rund 129× auf dem PC. Kein ESP-Benchmark.

Aus Heizungsmonitor ausführen. Für lokale Hardwaretests HOST, TAG und private Eingabepfade ersetzen. Ausgaben außerhalb des Repositories halten. Alte und neue Messungen nur an unveränderten abgeschlossenen Tagen durchführen. Die beiden Berlin-Referenzen müssen als 2026-12-01.csv und 2026-12-02.csv vorliegen. Hardwaretests lesen über HTTP, der ESP darf dabei seine abgeleiteten Indizes aufbauen.

```text
g++ -std=c++17 -O2 -UNDEBUG -I src tests/io_scale.cpp -o io_scale
g++ -std=c++17 -UNDEBUG -I src tests/io_range.cpp -o io_range
./io_scale
./io_range
node tests/io_export.mjs
python tests/io_device.py HOST ../privat/vorher.json --date TAG --large --runs 3
python tests/io_device.py HOST ../privat/nachher.json --date TAG --large --compare ../privat/vorher.json --runs 5 --direct-only
python tests/io_integrity.py HOST TAG ../privat/vorher.csv 0x0802
node tests/io_chart_device.mjs HOST TAG ../privat/vorher.csv 0x0802
node tests/io_export_device.mjs HOST TAG ../privat/vorher.csv json
node tests/io_export_device.mjs HOST TAG ../privat/vorher.csv csv govee
python tests/io_berlin_device.py HOST ../privat
```

Für die kleine Datei beide Läufe ohne --large und mit fünf Wiederholungen ausführen. Die Datei muss mehr als 24.096 Byte enthalten, im großen Test mehr als 1.004.096 Byte. Die Ergebnisdatei protokolliert auch Fehlschläge. Für den CI-Lauf sind weder WLAN-Zugang noch echte Nutzdaten nötig.
