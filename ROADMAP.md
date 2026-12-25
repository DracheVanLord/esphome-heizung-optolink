# Entwicklungsroadmap für den KW2-Heizungsmonitor

**Stand 14.12.2026 · Priorität kritisch · SD und I/O, Kandidat 2.6.4**

[Messbericht und reproduzierbare Vergleiche](PERFORMANCE.md). Maßstab sind identischer Inhalt, durchgehende Aufzeichnung und das 100×-Ziel je Operation. Keine Freigabe als dauerstabil allein aufgrund eines schnellen Teiltests.

- [x] Alte Firmware am realen Gerät messen, Fehlschläge und vollständige Übertragungen getrennt zählen. Flash privat sichern. Bestehende CSV und die abgeleiteten Tagesindizes weiterverwenden.
- [x] Taktvergleich vor dem ersten Schreiben, blockweiser Download, HTTP-Teilbereiche, Zeit- und Quellenauswahl, Diagnose im Dashboard und reproduzierbare Größenreihe.
- [x] Tagesabruf einer Messreihe auf wenige Anfragen begrenzen. Verlustfreie Tagespakete einschließlich Zeitprogramm-Zeilen, CRC32-Prüfung, automatische Vorbereitung des Vortags und Rückfall auf CSV implementieren. Abruf mit und ohne Paket getrennt bewerten.
- [ ] Ersten Abruf ohne Paket beschleunigen. Für große Analyseexporte die Zeitanker gebündelt bereitstellen und Fehlerbehandlung bei mehreren gleichzeitigen Aufrufern prüfen. Den automatischen WLAN-Wiederaufbau bei gezielt unterbrochener Verbindung testen.
- [ ] Unterspannung unter Last ausschließen. Dauerlauf mit angeschlossener Regelung, beiden Fühlern, parallel geöffneten Browsern und aktiver Govee-Aufzeichnung. Reale Datenlücken und verpasste Erfassungsintervalle an der Quelle prüfen.
- [ ] Tage ohne Index und große Bestände weiter beschleunigen. Zeitanker seitenweise bündeln, mehrere Tage pro Diagrammantwort abrufen, Grenzwerte für Wartezeit und Speicher in der Geräteprüfung überwachen.
- [ ] Ganzjahres- und Gesamtexport auf einer separaten Testkarte mit bekannten Prüfsummen, erneutem Verbindungsaufbau und Stromunterbrechung messen. Kein destruktiver Test am Produktivarchiv.

**Historischer Stand 05.12.2026 · Gerät wieder auf erster 2.4.0-Fassung · Kandidaten bis 2.5.12 nicht zuverlässig erreichbar · neuer Archiv-Absturz abgesichert, weitere Regressionsursache offen**

Die Aufgaben betreffen das lokale Webdashboard im Ordner [Heizungsmonitor](Heizungsmonitor/). Seine Optolink-Abfrage liest Heizungsdaten. Die separate ESPHome-Firmware im selben Repository kann laut [Projektbeschreibung](README.md) bereits das normale Raumsoll von Heizkreis 2 schreiben. Für den eigenständigen Heizungsmonitor ist die Bedienung über die Website ein langfristiges Ziel.

**Ausgangspunkt in Version 2.2.2.** Codierstände lassen sich bereits lesen und auf SD sichern. Der Katalog enthält profilabhängige Werkangaben. Nr. 05–07 und 17 bauen darauf auf. [Betriebsanleitung](Heizungsmonitor/BETRIEB-2.1.md)

Das Diagramm bietet bereits feste Zeiträume von 15 Minuten bis zu einem Jahr und die Auswahl eines einzelnen SD-Tages. Nr. 15 ergänzt vor allem die Zwischenstufen und einen frei wählbaren Ausschnitt mit Uhrzeiten. [SD-Verlauf und Zeitfenster](Heizungsmonitor/SD-ARCHIV.md)

## Aufgabenkatalog mit aktuellem Status

### Messwerte und SD-Wartung

| Nr. | Status | Aufgabe | Woran die Umsetzung erkennbar ist |
| --- | --- | --- | --- |
| 01 | Testing | Abgastemperatur ausblenden | An der vorgesehenen Anlage ist kein Abgassensor verbaut. Die Temperatur entfällt in den Live-Daten und der Kurvenauswahl. Vorhandene Messdateien bleiben lesbar. |
| 02 | Testing | Abgassensor-Status ausblenden | Auch die Statusanzeige entfällt in den Live-Daten und der Kurvenauswahl. Die Diagnose anderer Sensoren bleibt verfügbar. |
| 03 | Testing | Messwerte nach Geräteprofil filtern | Nach erfolgreicher Geräteerkennung erscheinen nur unterstützte Heizungsdatenpunkte. Ein vorübergehender Lesefehler wird am betroffenen Wert angezeigt. Govee und externe Rohrfühler bleiben unabhängig vom KW2-Profil sichtbar. Prüfen, welche dauerhaft unpassenden Abfragen entfallen können. |
| 04 | Testing | SD-Formatierung in die Wartung verschieben | Ganz unten auf der Seite steht ein zunächst geschlossener Bereich „Wartung“. Die Formatierung warnt vor Datenverlust und behält die ausdrücklichen Bestätigungen bei. Speicherstatus und Export bleiben am bisherigen Platz. |

### Codierungsebene 2 lesen und verstehen

| Nr. | Status | Aufgabe | Woran die Umsetzung erkennbar ist |
| --- | --- | --- | --- |
| 05 | Testing | Werkseinstellungen gegenüberstellen | Neben dem ausgelesenen Wert steht die für Geräteversion und Anlagenkonfiguration belegte Werkseinstellung mit Quelle und Seite der Serviceanleitung. Manuelle Referenzwerte sind separat beschriftet. Unbekannte Vorgaben bleiben offen. Ein Filter zeigt Abweichungen. |
| 06 | Testing | Codieradressen anklickbar machen | Ein Klick auf eine unterstützte Adresse öffnet eine Detailansicht mit Bezeichnung, aktuellem Wert und Erklärung der Funktion. |
| 07 | Testing | Einstellmöglichkeiten erklären | Die Detailansicht erläutert zulässige Werte, Einheit, Schrittweite, Wirkung und Abhängigkeiten. Die aktuelle Option ist markiert. Unklare Zuordnungen sind als solche gekennzeichnet. |
| 17 | Testing | Oberfläche der Codierungsebene 2 überarbeiten | Auf Handy und Desktop sind Gerätetyp, Anzahl der Adressen, Abfragestatus und Zeitpunkt der letzten erfolgreichen Abfrage auf einen Blick erkennbar. Suche und Kategorien führen zur gewünschten Adresse. Übersicht und Details sind zunächst rein lesend. |

### Kurvenauswahl und Verlauf

| Nr. | Status | Aufgabe | Woran die Umsetzung erkennbar ist |
| --- | --- | --- | --- |
| 13 | Testing | Kurven nach Funktion gruppieren | Einklappbare Gruppen für Raumklima (Govee H5179 mit Temperatur, Feuchte und Batterie), Brenner/Kessel, Heizkreis, Warmwasser/Zirkulation und Außentemperatur bündeln die unterstützten Kurven. Jede Gruppe zeigt die Anzahl gewählter Kurven. Leere Gruppen entfallen. Die Farben bleiben je Messreihe gleich, der Browser speichert die Auswahl. |
| 14 | Testing | Dashboardbereiche einzeln einklappen | Live-Daten, Verlauf, Codierungsebene 2, Konfigurator, Systemdiagnose, Speicher/Export und Wartung lassen sich über ihre Überschrift bedienen. Beim ersten Besuch sind Live-Daten und Verlauf offen. Danach merkt sich der Browser die Ansicht. Die Aufzeichnung läuft auch bei geschlossenen Bereichen weiter. |
| 15 | Testing | Mehr feste und freie Zeiträume anbieten | Schnellwahl für 15 und 30 Minuten, 1, 2, 3, 6, **10**, **12**, 24 und 48 Stunden, 3, 7, 14 und 30 Tage sowie den gesamten Verlauf. Start und Ende sind auch mit Datum und Uhrzeit wählbar. Zeitachse und Abfrage folgen der Auswahl. Spitzen, Brennerwechsel und Messlücken bleiben bei der Verdichtung erkennbar. |
| 16 | Backlog | Optional im Diagramm zoomen und verschieben | Einen Zeitausschnitt per Maus oder Touch wählen, verschieben und zur Live-Ansicht zurückkehren. Aktualisierungen halten den gewählten Ausschnitt. Feste Zeiträume aus Nr. 15 haben Vorrang, falls Zoomen die Aufzeichnung oder den ESP32 belastet. |

### Heizungssteuerung über die Website · langfristig

Die Freigabebedingungen für diese fünf Aufgaben stehen im Abschnitt [Schreibzugriff](#schreibzugriff).

| Nr. | Status | Aufgabe | Geplanter Umfang |
| --- | --- | --- | --- |
| 08 | Blocked | Raum-Solltemperatur einstellen | Normale und reduzierte Solltemperatur für den eindeutig erkannten Heizkreis getrennt anzeigen und gezielt ändern. |
| 09 | Blocked | Warmwasser-Solltemperatur einstellen | Den aktuellen Speicher-Sollwert lesen, den neuen Wert bestätigen und die Übernahme anzeigen. |
| 10 | Blocked | Neigung der Heizkennlinie ändern | Die Neigung für den ausgewählten Heizkreis mit der dokumentierten Schrittweite einstellen. |
| 11 | Blocked | Niveau der Heizkennlinie ändern | Die Parallelverschiebung getrennt von der Neigung einstellen und den zurückgelesenen Wert anzeigen. |
| 12 | Blocked | Einzelne Codieradressen ändern | Zuletzt umsetzen. Nur einzeln freigegebene Adressen erhalten in ihrer Detailansicht eine Änderungsmöglichkeit im gesonderten Expertenmodus. |

## In Arbeit

Nr. 01–07, 13–15 und 17 sind implementiert und am Prüfplatz teilweise beziehungsweise vollständig geprüft; Status Testing bis zu den offenen Feld- und Mobilprüfungen. Für Nr. 08–12 sind geschützte Vorschauoberflächen und Simulationen vorhanden; tatsächliche Hardware-Schreibvorgänge bleiben Blocked. Nr. 16 bleibt optional im Backlog.

## Abgeschlossene Teilprüfungen

Kompilierung, native C++-Prüfungen, JavaScript-Prüfungen, USB-Übertragung und Geräte-API-Tests sind durchgeführt. Bestehende SD-Daten wurden bytegenau verglichen. Desktop-Klappbereiche, Codiersuche/-details und normale Entwürfe wurden bedient. Dies ersetzt keine vollständige Prüfung an der Heizung oder auf einem Smartphone. Einzelheiten, Einschränkungen und Commits stehen im folgenden Entwicklungsprotokoll.

## Offene Prüfungen an der Anlage

Die folgenden Punkte stammen aus früheren Beobachtungen und Prüfplatztests. **Ursache oder Behebung sind für den Dauerbetrieb an der angeschlossenen KW2 unbestätigt.** Die Prüfergebnisse gehören jeweils zum getesteten Firmwarestand.

| Bereich | Beobachtung | Was vor Ort zu prüfen ist |
| --- | --- | --- |
| Erreichbarkeit und Aufzeichnung | Die Website war zeitweise unerreichbar. SD-Daten von Govee und Rohrfühlern weisen eine längere Lücke auf. Im internen Flash liegen für einen Teil dieser Zeit Raumklimawerte vor. | Über Nacht HTTP-Erreichbarkeit, Neustartgrund, freien Speicher und SD-Schreibergebnisse mit den Zeitstempeln jeder Quelle vergleichen. Aufzeichnung ohne WLAN, Wiederverbindung und einen größeren Export bei laufender Erfassung prüfen. Der zeitliche Zusammenhang mit dem Webausfall ist offen. |
| Optolink und Geräteerkennung | Die Kennung fehlte zeitweise oder enthielt Synchronisationsbytes (`0x0505`). Die Prüfung des Leseverhaltens am Prüfplatz deckt den Betrieb am Kessel nur teilweise ab. | Geräte- und Erweiterungskennung über mehrere Abfragen bestätigen. Nach einer Busunterbrechung die Wiederaufnahme prüfen, einen vollständigen Codierabruf mit dem Bedienfeld und zwei gespeicherte Codierstände miteinander vergleichen. Währenddessen die laufende Erfassung von Brennerwechseln prüfen. |
| DS18B20 und Govee | Für den auffälligen Heizungsrücklauf lag beim Ablesen des analogen Thermometers kein zeitgleicher digitaler Messpunkt vor. Die Genauigkeit am warmen Rohr ist offen. | Fühlerzuordnung (GPIO27 Heizungsrücklauf, GPIO4 Zirkulationsrücklauf), Montage und Rohwerte zeitgleich gegen ein Referenzthermometer prüfen, erst danach einen Offset bewerten. Bei ausbleibenden Govee-Paketen prüfen, ob Optolink und beide Rohrfühler weiter aufzeichnen. |

## Schreibzugriff

1. **Freigabe je Geräteprofil.** Zuerst Gerätekennung und stabilen Lesebetrieb einschließlich Wiederanlauf an der konkreten KW2 bestätigen. Für jede schreibbare Einstellung Adresse, Protokoll, Datenformat, Einheit, Bereich, Schrittweite und Abhängigkeiten anhand der passenden Geräteunterlagen belegen. Codierungsebene 2 folgt erst auf erfolgreich geprüfte normale Sollwertänderungen.
2. **Zugriff begrenzen.** Schreiben ist standardmäßig deaktiviert und erfordert bewusste Aktivierung, Authentifizierung, serverseitige Berechtigung und CSRF-Schutz. Der Zugang bleibt auf das geschützte lokale Netz begrenzt. Der ESP32 prüft jede Anfrage gegen eine Positivliste und die für diese Anlage gültigen Grenzen. Unbekannte und sicherheitsrelevante Adressen bleiben rein lesend.
3. **Eine Änderung bestätigen und prüfen.** Den bisherigen Wert frisch lesen und sichern. Vor einer Codieränderung zusätzlich den Konfigurationsstand auf SD sichern. Altwert, gewünschter Wert und Auswirkung vor dem Senden anzeigen. Erst die ausdrückliche Bestätigung löst einen einzelnen, mit den Leseabfragen koordinierten Schreibvorgang aus. Danach erneut lesen und vergleichen.
4. **Fehler nachvollziehbar machen.** Zeitstempel, Adresse, Altwert, Sollwert, Rücklesewert und Ergebnis protokollieren. Bei fehlender Bestätigung den Ausgang als unbestätigt anzeigen und automatische Wiederholungen begrenzen. Eine zulässige Wiederherstellung erfolgt bewusst anhand der Sicherung. Die lokale Bedienung und die Schutzfunktionen der Regelung haben Vorrang.
5. **Erprobung an der Heizung.** Bestätigung, Abbruch, ungültige Eingaben und Kommunikationsfehler zunächst simulieren. Jede reale Teständerung setzt die ausdrückliche Zustimmung des Anlagenbetreibers voraus.

## Entwicklungsphasen und Prüfprotokoll


Stand 28.11.2026. Statuswerte sind Backlog, Planned, In Progress, Testing, Done und Blocked.

| Phase | Priorität | Aufgabe | Status | Abhängigkeit und Prüfung |
| --- | --- | --- | --- | --- |
| 0 | Hoch | Bestand und Sicherung | Done | Version 2.2.2, COM6, SD verfügbar, am PC keine KW-Antworten |
| 1 | Hoch | Datenpunktfilter und Entfernung Abgas | Testing | Profilbasierte Unterstützung, externe Fühler immer erhalten, Historie erhalten |
| 1 | Hoch | Wartungsbereich und Formatierbestätigung | Testing | Formatierung auf echter Karte ist von allen Tests ausgeschlossen |
| 1 | Hoch | Gespeicherte aufklappbare Bereiche | Testing | Desktop, Mobilansicht und Neuladen prüfen |
| 2 | Hoch | Kurvenkategorien und Zeiträume | Testing | Bestehenden SD-Loader und Canvas-Darstellung erweitern |
| 2 | Hoch | Frei wählbarer Zeitraum | Testing | Zeitzone und Grenzen prüfen |
| 2 | Niedrig | Interaktiver Zoom | Backlog | Benutzerdefinierter Zeitraum vorhanden; Zoom nach Feldtest bewerten |
| 10 | Hoch | Netzwerk-/Aufzeichnungsstabilität | Testing | Unabhängige Aufgaben vorhanden, HTTP-Header-Wartezeit gezielt begrenzen und am Gerät nachprüfen |
| 3 | Hoch | Codiersuche, Kategorien, Details | Testing | Zentrale Dokumentationsdaten, bestehende Leseabfrage erhalten |
| 3 | Hoch | Verifizierte Werkvorgaben und Optionen | Testing | KW2-Serviceanleitung, unbekannte Angaben kennzeichnen |
| 4 | Mittel | Vorbereitete Heizungssteuerung | Testing | Werte lesen, Entwürfe, Bestätigung und serverseitige Sperre |
| 4 | Hoch | Reale authentifizierte Schreibvorgänge | Blocked | Ausdrückliche Freigabe für Hardwaretests und Nachweis stabiler Kommunikation erforderlich |
| 5 | Mittel | Vorbereiteter Expertenmodus | Testing | Positivliste, Grenzen und simulationsbasierte Prüfung |
| 5 | Hoch | Reale Codieränderungen | Blocked | Phase 4 verifiziert, sichere freigegebene Adressen und ausdrückliche Testfreigabe erforderlich |

## Bereits umgesetzt

Unabhängige Erfassung und SD-Schreibaufgabe, Watchdog, WLAN-Wiederverbindung, Fehlerdiagnose, persistente Fühler-Offsets mit Rohwerten, SD-Verlauf, Zeitraum-Summen, gewichtete Tagesmittel, Analyse-JSON und lesende KW2-Codierprofile sind vorhanden. Die frühere Ausfallnacht ist untersucht. Eine eindeutige Ursache für den damaligen Gesamtausfall ist aus den alten Aufzeichnungen weiterhin nicht nachweisbar.

## Prüfungen und Einschränkungen

Native KW- und Netzwerkprüfungen, JavaScript-Tests, öffentlicher Firmware-Build und GitHub CI waren für 2.2.2 erfolgreich. Neue Phasen benötigen eigene Prüfungen. Der angeschlossene ESP ist am PC und hat aktuell keine Optolink-Antworten. Die reale Prüfung an der Heizungsregelung bleibt gesondert zu dokumentieren.

## Phase 0/1: 28.11.2026

Sicherung: vollständiger 4-MB-Flash, Quellstand, System-/Codierstatus und beide vorhandenen Tagesdateien lokal unter ESP32-Starter/Sicherung/Frontend-20261128-210419. Keine SD-Dateien gelöscht oder formatiert, keine Fühlerkorrektur geändert.

Version 2.3.0 auf COM6 übertragen: Prüfsummen bestätigt, API erreichbar, SD bereit, Govee-WebSocket liefert Messungen. Native KW-Tests und Dashboard-Tests erfolgreich; RAM 20,5 %, Flash 65,2 %. Desktopanzeige und Wiederherstellung eines geschlossenen Live-Bereichs nach Neuladen in Chrome geprüft. Die Abgaswerte fehlen in der Kurvenauswahl. Wartung standardmäßig geschlossen; Formatierung benötigt zusätzlich zu beiden Kartenbestätigungen einen USB-Wartungsschlüssel und das Wort FORMATIEREN. Keine echte Formatierung getestet. Profilmasken aus vorhandenen KW2-Datenlisten, Identifikation jetzt mit vier Bytes. Im aktuellen Katalog sind die verbleibenden regulären Messadressen in allen vier KW2-Profilen enthalten; keine anhand von Kommunikationsausfällen erfundene Ausblendung.

Ausstehend: reale Profilidentifikation und Messungen an der Heizungsregelung, Smartphoneprüfung, Langzeittest. Am PC weiterhin keine KW-Antworten; deshalb kein Nachweis eines Fehlers an der Heizungsanlage. Bei schwachem WLAN brach ein historischer Browserabruf ab; Teilwerte werden ausdrücklich als unvollständig gekennzeichnet, Wiederholung erfolgt. Der Sicherungsabruf über kleine Abschnitte war vollständig erfolgreich.

## Phase 2: 28.11.2026

Fünf Kurvenkategorien mit persistenter Einzelklappung, stabilen Farben und Auswahlzählern. Alle gewünschten Zeiträume plus die vorhandene Jahresansicht erhalten; Gesamtzeitraum ermittelt die SD-Tagesdateien. Benutzerdefinierte Grenzen mit Uhrzeit in Europe/Berlin, fehlende Frühlingsstunde wird abgelehnt, doppelte Herbststunde wählbar. Der Ausschnitt bleibt nach Anwenden fest. Datenabrufe jetzt 8-KB-Blöcke, keine vollständige historische Datei im ESP-RAM. Numerische Mittelwerte mit Min/Max-Spanne, stündliche Browserverdichtung bewahrt Temperaturspitzen und Ein-/Aus-Wechsel. Keine Interpolation über fehlende Daten, Teilabrufe bleiben kenntlich. X-Achse entspricht der gewählten Grenze.

Version 2.3.1 kompiliert (RAM 20,5 %, Flash 65,6 %) und mit bestätigten Prüfsummen übertragen. JavaScript-Tests für Berlin/DST, ungültige Datumswerte, kurze Zustandspulse, Temperaturspitzen, Tagesmittel und alte Funktionen erfolgreich. Native KW-Lesetests erneut erfolgreich. In Chrome Kategorien, Auswahlzähler, benutzerdefinierte Eingaben, Anwenden und Live-Rückkehr geprüft. Nach der Sichtprüfung Eingabebreite und Kategorienreihenfolge korrigiert. Metadaten werden auch bei aktivem WebSocket nachgeladen, damit eine später gelungene Profilidentifikation berücksichtigt wird.

Offen: Langzeitarchiv über viele Monate/Jahre und reale Smartphoneprüfung. Ein echter Jahresdatensatz liegt nicht vor; Reduktionslogik mit Testdaten geprüft. Optionalen freien Zoom zurückgestellt: zuverlässige freie Zeitraumeingabe ist vorhanden, zusätzliche Zoom-/Pan-Last soll erst nach Feldtest folgen. Während großer Archivabfragen bleibt die unabhängige Mess-/Schreibaufgabe bestehen; vollständiger Nachweis aller Ausfallsituationen steht aus.

## Phase 3: implementiert, Prüfung läuft

Zentrale strukturierte Codierfakten in data/coding_docs.json: 88 Definitionen aus der KW2-Serviceanleitung 5851 296, Ausgabe 9/2002, Seiten 94–111. Seiten 94, 98, 100, 102, 104, 106, 108 und 110 zusätzlich als Bild kontrolliert. Suchfunktion, acht Funktionskategorien, Werkabweichungsfilter, Profilfilter, Messzeit/Anzahl/Abfragefortschritt und Detaildialog hinzugefügt. Optionen, Rohwertbereiche, Einheiten, Abhängigkeiten, Variantenhinweise und Quellen werden bei Bedarf über /api/codes/docs geladen. Unbekannte Angaben und nicht bestätigte Anwendbarkeit (z. B. Vitocrossal-Sonderwerte) bleiben ausdrücklich kenntlich. Historische Referenzwerte werden nicht als Live-Werte ausgegeben.

Softwaretests für Quellenbereiche, bekannte/bedingte Werkwerte, Kategorien, Suche und Profilfilter erfolgreich. Kompilierung: RAM 20,5 %, Flash 68,1 %. 2.3.2 mit bestätigten Prüfsummen auf COM6 übertragen. Hardware-/Browserprüfung läuft; nach dem Upload war die Netzwerkverbindung zeitweise nicht erreichbar.

Bekannte Dokumentationslücke: B5 auf Seite 106 nennt überlappende Größer-Bedingungen. Keine stillschweigende Reparatur als vermeintlich verifizierte Heizlogik. Neuere, in dieser Anleitung nicht beschriebene Codierungen bleiben ohne erfundene Optionen. Alle Codier-Schreibzugriffe sind gesperrt.

Phase-3-Browserprüfung: ESP nach USB-Diagnose erreichbar; SD bereit, Govee-Messungen und SD-Schreibaufgabe aktiv, keine KW-Antworten. Suche nach 0x7790 reduziert die Liste auf eine Zeile. Detaildialog zeigt Werk-Rohwert 128, manuelle Referenz 10, Umrechnung ×10 Minuten, Quellenlink Seite 102 und Schreibsperre. Geladenes Geräteprofil wird am PC korrekt als unbestätigt angezeigt. Kein Live-Wert wurde aus einem Referenzwert erzeugt. Weiterer Test an der Heizung bleibt erforderlich.

## Phase 4: Simulation der normalen Steuerung

Sieben feste Schlüssel für normale/reduzierte Raum-Sollwerte A1/M2, Warmwasser-Soll, Neigung und Niveau M2. Zusätzliche reduzierte Raum-Sollwerte werden lesend erfasst. Adressen und Ein-Byte-Formate gegen vcontrold xml/300/vito.xml und die KW2-Datenlisten abgeglichen. Keine tatsächlichen F4-Schreibbefehle implementiert oder versendet. Quellenvergleich bestätigt das allgemeine KW2-Schreibschema 01 F4; das ist ausdrücklich keine Bestätigung eines erfolgreichen Schreibens an diesem Gerät.

Vorschau standardmäßig aus, Browserentwürfe separat gespeichert, Wartungsschlüssel nur im aktuellen Eingabefeld. Serverseitig: strenge Origin-Prüfung, eigener Header, Besitzer-Schlüssel, Positivliste, Ganzzahlprüfung, Bereich, Schrittweite, ausdrückliches SIMULIEREN. HTTP-POST auf /api/control/apply bleibt immer 423; GET kann nichts übertragen. Simulationsereignisse als control_sim im SD-Protokoll und Analyse-JSON ausdrücklich als nicht übertragene Entwürfe beschrieben. Keine Rückleseverifikation vorgetäuscht: angezeigt wird der zuletzt frisch empfangene Wert.

Native Softwareprüfung: unbekannte Schlüssel, ungültige Schritte, Grenzen und alle 65.536 realen Schreibadressen abgewiesen. JavaScript-Tests erfolgreich. Firmware-Build und Prüfung auf dem Gerät laufen. Reales Read-before/write/read-after mit Transaktionssicherung, Vergleich und kontrolliertem Rollback bleibt Blocked: echte Kommunikation am Aufstellort plus ausdrückliche Testfreigabe fehlen. Ein NVS-Schalter kann die Sperre nicht aufheben.

Phase-4-Prüfung: erfolgreicher Einzelbuild RAM 20,6 %, Flash 68,6 %; App-Partition übertragen und Prüfsumme bestätigt. Ein überlappender lokaler Build war zuvor wegen fehlender Objektdatei fehlgeschlagen; gestoppt und einzeln erfolgreich wiederholt. Geräte-API-Tests bestehen: fehlende Anmeldung und fremder Origin 403, falsche Schlüssel/Werte/Schritte/Bestätigung 400, echte Übertragung 423, GET 404, erlaubte Simulation 200 mit transmitted=false. Im Browser Standardmodus aus, Entwurf hervorgehoben, Entwurf nach Neuladen erhalten und Modus wieder aus; Testentwurf anschließend verworfen. Keine Heizungsparameter verändert. Layoutabstände nach der Sichtprüfung korrigiert. Der weiterhin laufende Govee-/SD-Betrieb ist sichtbar.

## Phase 5: Experten-Simulation

Separater, standardmäßig deaktivierter Expertenmodus. Einzige Vorschau-Adresse: 73 / 0x6773, 0–7 ganzzahlig. Zusätzliche Expertenbestätigung wird auch auf dem ESP geprüft. Alle realen Codier-Schreibadressen bleiben gesperrt; die vollständigen 133 Einträge sind in SCHREIBZUGRIFF.md aufgeführt. Brennersicherheit, Anlagenbegrenzungen, Frostschutz, Reset und unbekannte Adressen erhalten keinen freien Schreibzugriff. Fachwerte ohne sichere Protokollzuordnung sind ausgeschlossen; für 0x6762 wurde ein Ein-/Zwei-Byte-Konflikt zwischen Quellen dokumentiert.

Native Tests der Wertebereiche und vollständigen Schreibsperre sowie JavaScript-Tests beider Bestätigungswege erfolgreich. Abschlussstand 2.3.4 kompiliert: RAM 20,6 %, Flash 68,9 %. Aufspielen und abschließende Geräte-/Browserprüfungen laufen. Reale Hardwaretransaktionen bleiben Blocked, unabhängig von der fertigen Vorschau.

## Noch ausstehende Feldprüfungen

- Gerätekennung und alle profilbezogenen Mess-/Codieradressen am angeschlossenen Lesekopf prüfen.
- Mehrtägiger Aufstellort-Test einschließlich WLAN-Verlust, NTP-Ausfall und Wiederanlauf; keine eindeutige rückwirkende Ursache des alten Ausfalls behaupten.
- Echte Smartphonebedienung und großes mehrjähriges SD-Archiv; vorhandene Daten und Software-Fixtures ersetzen diese Feldtests nicht.
- Reale Schreibtransaktionen erst nach gesonderter ausdrücklicher Hardwarefreigabe entwickeln und testen. Keine Parameter während dieser Entwicklung verändert.

Abschlussprüfung 2.3.4: alle normalen und Experten-API-Schutztests auf dem ESP erfolgreich. Bytevergleich der unveränderten Tagesdatei 27.11. und der ursprünglichen 789.064 Bytes vom 28.11. erfolgreich. Die heutige Datei wuchs auf 794.595 Bytes, beide Simulationsereignisse eindeutig als control_sim vorhanden. Bestehende Fühler-Offsets gegenüber der Sicherung unverändert. Während der Prüfungen Govee-/SD-Schreiben ohne Fehler oder verworfene Zeilen, Queue leer, keine WLAN-Trennung/kein Neustart während des Archivtests.

Netzwerk-Stautest: 20 Statusabfragen, maximal 1,448 Sekunden, unterbrochene WebSocket-Kopfzeile 0,204 Sekunden, vollständiges gzip-Dashboard 37.510 Bytes / 1,649 Sekunden. Ein absichtlich stockender Transfer wurde abgebrochen, kein Neustart. Die bisherige maximale Web-Hauptschleifenpause betrug allerdings 10.061 ms; HTTP-Header-Timeouts werden gesondert untersucht. Unabhängige Erfassung war nicht betroffen.

Browserprüfung des Expertenbereichs und Mobilansicht noch offen: Computer Use wurde beim Wechsel der Browser-Testansicht automatisch beendet, da die Browseradresse nicht zuverlässig feststellbar war. Keine Umgehung versucht. Desktopbereiche, Codiersuche/-details und normale Entwürfe wurden zuvor tatsächlich bedient. APIs/JavaScript sind separat geprüft; das ersetzt keine Smartphoneprüfung.

## Ergänzung: begrenzte HTTP-Header-Lesezeit

Der lokale Arduino-WebServer 2.0.17 setzt nach einer Abfrage einen Sekunden-Timeout auf den WiFiClient. Bei Wiederverwendung kann dadurch ein unvollständiger Request mehrere Sekunden in readStringUntil warten. Die eigene BoundedWebServer-Klasse übernimmt jetzt die vorhandene Client-Annahme und setzt vor dem Parser ausdrücklich den Stream-Timeout in Millisekunden auf 250 ms. Der bestehende Parser und alle Routen bleiben erhalten; keine neuen Web-Abhängigkeiten. Langsam unvollständig eintreffende Header dürfen abgebrochen werden und müssen vom Client erneut gesendet werden. POST-Body-Zeitlimits des Frameworks sind damit nicht vollständig neu implementiert.

Netzwerktest ergänzt um absichtlich unvollständige HTTP-Kopfzeile und eine überprüfte Obergrenze von 2,5 Sekunden für die folgende Statusantwort. Version 2.3.5 wird hierfür separat kompiliert und auf dem Gerät geprüft.

Prüfergebnis 2.3.5: Build erfolgreich (RAM 20,6 %, Flash 68,9 %), USB-App-Übertragung mit bestätigter Prüfsumme. Unvollständige HTTP-Kopfzeile 1,026 s bis zur folgenden Statusantwort, unterbrochene WebSocket-Kopfzeile 1,826 s. 20 Statusabfragen unter absichtlichem Rückstau ohne Neustart, langsamste 5,153 s, maximale gemessene Hauptschleifenpause 5.013 ms. Der Header-Fall ist begrenzt; dies belegt keinen durchgehend verzögerungsfreien Webserver. Vollständiges komprimiertes Dashboard in 1,008 s. Geräte-Schutztests normal/Experte erneut erfolgreich. SD-Tagesdatei und ursprünglicher heutiger Dateianfang erneut bytegenau erhalten. Während der Tests Queue leer, keine Schreibfehler/verlorenen Zeilen und keine WLAN-Trennung; Govee wurde weiterhin aufgezeichnet. Aufstellort-/Langzeitprüfung bleibt erforderlich.

## Gesicherte Entwicklungscommits

| Phase | Commit | Inhalt |
| --- | --- | --- |
| 1 | e401172 | Bereinigung, Profilstatus, Klappbereiche und geschützte Wartung |
| 2 | d61f9d2 | Kurvenkategorien, Zeitbereiche, Berlin/DST und Extremwerte |
| 3 | c3d1870 | Zentrale Codierdokumentation, Suche/Filter und Details |
| 4 | e64f342 | Authentifizierte normale Vorschau, echte Übertragung gesperrt |
| 5 | df5e206 | Zusätzliche Expertenvorschau, Sperrliste und Tests in CI |

Die zusätzliche HTTP-Korrektur ist in a417039 gesichert; 4afa30f führt die zwischenzeitliche GitHub-Roadmap zusammen. Öffentliche Quellen wurden auf lokale WLAN-Secrets, privaten Wartungsschlüssel und Build-Dateien geprüft; diese sind nicht enthalten. Die seit Entwicklungsbeginn zusätzlich im Fork veröffentlichten Roadmap-Änderungen werden beim Zusammenführen erhalten. Es erfolgt kein Force-Push.


## Erweiterung 2.4: Anmeldung, Bedienung und Zeitprogramme (30.11.2026)

Die bisherigen 17 Aufgaben und ihre offenen Feldtests bleiben bestehen. Quellen, Schutzmodell und begrenzte Recovery sind in [PASSWORT-UND-ZEITPLAENE.md](Heizungsmonitor/PASSWORT-UND-ZEITPLAENE.md) dokumentiert. Keine neue Aufgabe gilt allein aufgrund eines Builds als vollständig erledigt.

| Nr. | Status | Aufgabe / Umsetzung und verbleibende Prüfung |
| --- | --- | --- |
| 18 | Software geprüft, Gerätetest offen | Authentifizierung vereinheitlicht; alte Schlüssel entfernt; 17 POST-Routen inventarisiert. NVS-Passwortdatensatz, PBKDF2, Sitzungen, CSRF und Origin-Prüfung; echte HTTP-/Lasttests nach USB-Update. |
| 19 | Software geprüft, Gerätetest offen | Login/Logout, Passwort anzeigen, Passwort ändern, Fehlermeldungen, Ablauf und Fehlversuchsbegrenzung. Kein Standardpasswort; Besitzer vergibt sein Passwort erst im lokalen Dialog. |
| 20 | Implementiert, Gerätetest offen | USB-Ersteinrichtung und begrenzte Passwortwiederherstellung mit lokalem Windows-Dialog. Kein öffentlicher Reset. Erhalt von WLAN, SD-Daten und Offsets am Gerät noch kontrollieren. |
| 21 | Browser geprüft, Feldtest offen | Gemeinsame Layoutregeln, einheitliche Eingaben, umbruchfähige Beschriftungen, klare Fokusrahmen. Sieben Breiten 320–1920 px samt fokussierter Temperatur, Wochenplan-Editor, Login- und Codierdialog geprüft. Echter Smartphone-/Zoomtest offen. |
| 22 | Recherche dokumentiert | Gerätekennung 2098/0002 lesend bestätigt; Quelleninventar Get/Set und Formate. Keine Vermutung wird als bestandener Geräteschreibtest bezeichnet. |
| 23 | Lesen/Entwurf implementiert, Schreiben blockiert | Betriebsprogramme und Sparbetrieb A1/M2: neue lesende Datenpunkte und getrennte Entwurfsfelder. 03/04-Zuordnung und A1/M2-Konfiguration vor Schreibfreigabe klären. |
| 24 | Lesen/Entwurf implementiert, Schreiben blockiert | Partybetrieb und Partytemperatur A1/M2. Dauer/automatisches Ende nicht aus Statusbit ableiten. Ferienprogramm: Backlog, kein bestätigtes Datumsprofil. |
| 25 | Format softwaregeprüft, Gerätetest offen | Vier Tageszeitphasen, 8 Bytes, 10 Minuten, FF-Paare, 24:00, Montag–Sonntag und vier Adressbereiche. Keine modellfremden Adressen. Automatik-Modus/WW-Sonderphase/Umstellungsstunde noch nicht bestätigt. |
| 26 | Implementiert, Gerätetest offen | Koordinierter lesender Wochenplanscan aller 28 Tagesadressen mit Timeout und Profilprüfung. Native Tests prüfen alle Adressen und fehlende Antworten. Echte Displaywerte vergleichen. |
| 27 | Browser geprüft, Gerätetest offen | Drei farbige Wochenansichten, Heizkreisauswahl, Tageseditor, Kopieren, lokale Entwürfe, Verwerfen, Überlappungsprüfung; keine Live-Beispielpläne. Entwürfe per authentifizierter API prüfbar. |
| 28 | Teilweise vorbereitet, blockiert | Transportvertrag für frisches Lesen, Sicherung, einmaliges Schreiben und Rücklesen am Fake getestet. Produktionsadapter, persistente Transaktionssicherung, Mehrtages-Teilfehler und reale Schreibfreigabe fehlen; beide Apply-Endpunkte bleiben 423. |
| 29 | Software geprüft, Gerätetest offen | Sicherheits-/Fehlerprüfung und Regressionstests erweitert. Keine SD formatiert, keine historischen Daten verändert, keine Heizungsparameter geschrieben. |
| 30 | Build bestanden | Öffentlicher 2.4-Build ohne WLAN-Geheimnisse kompiliert. Privater Build und App-Flash am 04.12.2026 mit geprüftem Hash ausgeführt. Historischer CSV-Datensatz und 1.554 Raum-Messpunkte identisch erhalten. Alle 63 bisherigen SD-Dateien vorhanden. |
| 31 | Vorbereitet, wartet auf Hardwaretermin | Auth-/Recovery-/NVS-/Last-/Wochenplan-Tests am ESP. Vor tatsächlichen Heizungsänderungen ausdrücklich konkrete Zustimmung einholen. |
| 32 | Dokumentiert | README, Optolink-Beleginventar, Passwort-/HTTP-Risiken, Recovery und Prüfumfang aktualisiert. HTTPS technisch möglich, in dieser Architektur nicht umgesetzt. |


### Geräteprüfung 04.12.2026

Für Nr. 18/19/29 wurden die 13 geschützten administrativen POST-Routen ohne Sitzung direkt am Gerät geprüft (jeweils 401). Passwortvergabe erfolgt ausschließlich durch den Besitzer im geöffneten lokalen USB-Dialog; Login-/Persistenz-/Recovery-Tests sind noch offen. Keine Heizungsparameter geändert, keine SD formatiert. Nicht erkannte kabelgebundene Fühler und fehlende Optolink-Identifikation waren bereits im Vorzustand so; reale Zeitplan- und Schreibtests bleiben offen.


Nachtrag 04.12.: Passwort durch den Besitzer im lokalen USB-Dialog vergeben. Persistenz nach kontrolliertem Neustart via USB-Status und Web-API ohne Speicherfehler bestätigt. Kein Passwort oder Prüfwert gelesen; erste Besitzer-Anmeldung und die übrigen authentifizierten Tests bleiben offen.

Webserver-Nachtrag 04.12.: 2.4.1 privat kompiliert und nur App-Partition aktualisiert. Begrenzte HTTP-Fristen für große Seiten/kurze Funkunterbrechungen verlängert und abgebrochene feste Antworten sauber geschlossen. Zwei vollständige gzip-Seitenabrufe mit nachfolgenden Statusabfragen ohne weiteren Neustart bestanden. Passwort und SD weiter verfügbar. Zeitweise LAN-Unerreichbarkeit bei schwachem Empfang war zuvor beobachtet worden; längerer Betrieb am vorgesehenen Standort ist noch zu prüfen.

Abschließende Wiederholung: eine weitere Seitenantwort erneut unvollständig, integrierter Browser mit Zeitüberschreitung. Systemstatus danach erreichbar, kein Neustart, Empfang −80 dBm. Netzwerkfehler bleibt ausdrücklich offen; keine bestätigte dauerhafte Behebung durch 2.4.1.

2.4.2 / gleicher Hardwaretermin: Auswahl des stärksten passenden AP auf allen Kanälen; begrenzte asynchrone Nachsuche bei schwachem Signal mit 12-dB-Mindestverbesserung und Wechselpause. BSSID-Festlegung nur im RAM, bei Verbindungsverlust wieder lösbar. Kanal 6 mit etwa −50 statt schwacher Kanal-1-Verbindung um −80 dBm beobachtet, Website und Live-WebSocket im Browser erfolgreich. Früh sichtbarer Ladefehler mit manuellem Neuladen ergänzt; ursprüngliche kürzere HTTP-Fristen wiederhergestellt. Langzeit-/AP-Ausfall-/Besitzer-Login-Tests bleiben offen.

Netzwerk-Nachprüfung 2.4.2: zusätzliche Begrenzung der Socket-Schließphase über SO_SNDTIMEO. Unveränderter Gerätetest mit unvollständigen Headern und nicht lesenden Clients bestanden: 20 Statusantworten, höchstens 4,835 Sekunden, kein Neustart; danach vollständige Verlaufsdaten und gzip-Seite in 0,87 Sekunden. Einzelheiten und Grenzen im Geräteprotokoll.

Anschließender normaler Gerätetest und Datenerhalt bestanden: historischer CSV-Tag bytegleich, alle 1.554 gesicherten Raum-Messpunkte identisch, Passwort und Offsets erhalten. Letzter Empfang −74 dBm auf Kanal 13; eine dauerhaft starke Funkverbindung ist nicht zugesichert. Kontrollierter AP-Wechsel-/Ausfalltest weiter offen.


### Historische Kurven und begrenzte Speicherlast 2.5.1

Der Kurvenkatalog ist in der Website enthalten und benötigt keine aktuelle Optolink-Antwort. Historische Kurven bleiben bei fehlender Verbindung und Profilwechseln erhalten. Zusatzarchive werden getrennt geladen; ein Fehler der Zeitraum-Summen verhindert keine Kurvenabfrage. Abgebrochene Auswahl- und Hintergrundabrufe, kurze Zustandswechsel sowie vollständige, versionsgebundene Programmteile haben Regressionstests. Index-Leseantworten sind gegen gleichzeitiges Überschreiben geschützt. Ungeordnete Zähler werden mit begrenzten stündlichen Batches sortiert. Die Steuerungsübersicht wird aus einem kleinen Snapshot in zwei Durchläufen gesendet, ohne doppelte vollständige JSON-Kopie.

Privater Build und App-Flash mit überprüftem Hash ausgeführt. Zwei geschlossene SD-Tage wurden vollständig messpunktweise gegen vorhandene Original-CSV verglichen; Zählerdifferenzen und Stundenmittel stimmten. Im Browser wurde ein vollständiger Berliner Tag mit mehreren historischen Kurven und Zeitraum-Summen bei fehlenden Live-Optolink-Antworten angezeigt. Frühere Kandidaten zeigten erneut unvollständige Antworten und zeitweise LAN-Unerreichbarkeit bei laufender Aufbereitung; die erfolgreiche Tagesansicht ist daher keine Zusicherung dauerhafter Netzwerkstabilität. Weitere Geräte-/Last- und Langzeitergebnisse sind getrennt zu beurteilen.

USB-Diagnose: `HM-NET PROBE` prüft das Gateway mit drei Paketen, `HM-NET PROBE <IPv4>` ein ausdrücklich gewähltes Ziel. `HM-NET RECONNECT` stößt genau einen neuen WLAN-Verbindungsaufbau ohne ESP-Neustart an; Mess-/SD-Tasks laufen weiter. Kein Netzwerk-Endpunkt stellt diese USB-Befehle bereit. Keine Passwörter werden ausgegeben, keine Router-Konfiguration geändert.


### Nachtrag 2.5.2: erneut ausgefallene Verbindung

Nach zunächst erfolgreichem Neuladen und historischem Tagesabruf meldete der Besitzer erneut einen fehlgeschlagenen Archivabruf. USB zeigte laufende Erfassung und fehlerfreie Govee-SD-Schreibvorgänge; selbst eine kleine Statusanfrage vom PC scheiterte. Ein gleichzeitig über USB ausgelöster Router-Test lieferte drei Antworten, während vom PC kein ARP-Eintrag für den ESP verfügbar war. Ein einmaliger WLAN-Neuaufbau ohne ESP-Neustart stellte den Zugang wieder her. Die erfolgreiche Teilprüfung von 2.5.1 belegt daher keine dauerhafte Behebung.

2.5.2 ergänzt eine nicht wartende Ankündigung ausschließlich der eigenen zugeteilten IP-/MAC-Adresse im lokalen Netz, beim Verbinden und danach einmal pro Minute. Die ARP-Operation läuft im zuständigen lwIP-Thread. `HM-NET ANNOUNCE` stößt denselben einzelnen Vorgang über USB an. Keine Änderung von WLAN-Zugangsdaten, IP-Konfiguration oder Router-Einstellungen und kein neuer automatischer Neustart-/Reconnect-Zyklus. Die Wirkung wird am Gerät geprüft; die genaue Ursache des Netzwerkfehlers ist weiterhin offen.

Zusätzlich werden bereits aufbereitete Zählerstatistiken bei einem reinen Govee-Anhang unverändert wiederverwendet. Ohne neue Brenner-Zählerwerte wird der ganze Tag nicht noch einmal für diese Zähler sortiert. Die Rohdateien bleiben erhalten.


### Nachtrag 2.5.3: zusammenhängender Arbeitsspeicher und wartende Clients

Der mehrminütige Vergleich mit 2.5.2 enthielt erneut Ausfälle kleiner Statusabfragen trotz erfolgreich gesendeter ARP-Ankündigung. Während der Archivaufbereitung war der größte freie Block des tatsächlich byteweise nutzbaren RAM zeitweise nur rund 1,4 KiB groß; eine Netzwerk-Task konnte nicht mehr angelegt werden. Die allgemeinere Heap-Angabe enthält beim ESP32 außerdem Speicher, den diese Operationen nicht gleichermaßen verwenden können. Die ARP-Hypothese genügt daher nicht zur Behebung; automatische Ankündigungen sind wieder abgeschaltet.

2.5.3 initialisiert Bluetooth vor der Archiv-Arbeitsbereichsreservierung und öffnet die lokalen Listener erst danach. Ein einmal reservierter Arbeitsbereich wird zwischen Statistiken und stündlichen Zählerbatches wiederverwendet. Dadurch müssen diese großen Felder nicht zwischen bereits aktiven Netzwerkpuffern neu angelegt und freigegeben werden. Die Warteschlange des HTTP-Listeners ist auf eine wartende Verbindung begrenzt. Ein Browser-Vorabkontakt ohne Daten wird nach 250 ms geschlossen, statt weitere Anfragen bis zu fünf Sekunden aufzuhalten. Ein neuer Gerätetest prüft ausdrücklich diesen Fall. Prüfung am Gerät und längerer Betrieb bleiben getrennt von Build-/Unit-Ergebnissen zu berichten.

### Nachtrag 2.5.4: gültiger WebSocket-Status und kleinerer Arbeitsbereich

Auch 2.5.3 war erneut zeitweise weder vom PC noch vom Smartphone live erreichbar. Die zunächst sichtbare Smartphone-Oberfläche war kein Nachweis einer aktiven Geräteverbindung; der Nutzer bestätigte anschließend auch dort einen nicht erreichbaren Gerätestatus. Am PC fehlten währenddessen ARP-Antworten, während der ESP über USB weiterhin WLAN und fehlerfreie Govee-/SD-Aufzeichnung meldete. Der größte byteweise nutzbare freie Block lag unter 2 KiB. Ein weiterer Test konnte deshalb keine Ping-Task anlegen. Eine eindeutige Ursache sämtlicher Netzwerkunterbrechungen ist damit noch nicht bewiesen. Keine feste Windows-Gerätezuordnung, Firewall- oder Routeränderung vorgenommen.

Bei der Prüfung fiel außerdem ein konkreter Formatfehler auf: Die umhüllte WebSocket-Diagnose erhielt vor dem ersten Prüfobjekt ein überflüssiges Komma. 2.5.4 verwendet einen ausdrücklichen ersten Eintrag und einen begrenzten gemeinsamen Sendepuffer für Mess- und Statusnachrichten. Bei Überlauf wird kein unvollständiges Dokument veröffentlicht. Der Archiv-Arbeitsbereich benötigt statt vier Statistikfeldern pro Messgröße nur ein Feld pro Messgröße beziehungsweise den schon vorhandenen stündlichen Zählerbatch. Die Tagesabschnitte entstehen aus gespeicherten Stundenstatistiken; ungleichmäßige Messhäufigkeiten werden weiter nach Messpunktzahl gewichtet. Zustandswechsel bleiben in den kompakten Messzeilen erhalten.

Privater Build und App-Flash erfolgreich. Der neue lesende Gerätetest `tests/realtime_device.py` hat echte Mess- und Diagnoseframes über die WebSocket-Verbindung empfangen und beide als JSON geparst. Weitere Prüfung von Verlauf, Datenerhalt und mehrminütiger Erreichbarkeit läuft. `HM-NET STATE` bietet über das physische USB-Kabel eine einmalige lesende Momentaufnahme der TCP-Zustände und belegten Sendedaten; kein automatischer Neustart oder WLAN-Wechsel wird dadurch ausgelöst.

### Nachtrag 2.5.5: wiederverwendbare HTTP-Verbindungen

Im anschließenden Test von 2.5.4 antworteten zunächst acht Statusabfragen, anschließend fielen drei nacheinander aus. USB zeigte zahlreiche TIME_WAIT- und FIN_WAIT-Verbindungen sowie den ausdrücklichen Bibliotheksfehler „Not enough memory to allocate buffer“. Ein belegter Empfangspuffer und eine nicht erreichbare Website sind damit beobachtet; der vorherige Kandidat gilt nicht als dauerhaft behoben.

Der gepinnte Arduino-WebServer schließt standardmäßig jede Antwort. 2.5.5 ergänzt im vorhandenen Adapter Wiederverwendung für körperlose HTTP/1.1-GETs. Derselbe SDK-Parser und dieselben Routen prüfen jede Anfrage. HTTP/1.0, ausdrücklich gewünschtes Connection: close, POST und Anfragekörper werden weiterhin geschlossen. Leerlauf ist auf 250 ms, die Zahl aufeinanderfolgender Anfragen auf 63 begrenzt; ein anderer Client muss nicht unbegrenzt warten. Fehlerhafte oder abgebrochene Antworten werden geschlossen. Header-Umschreibung und Teilfehler erhalten native Regressionstests; ein lesender Gerätetest prüft mehrere echte Antworten auf genau einer Verbindung sowie die Wartezeit eines zweiten Clients. Build erfolgreich; Geräteprüfung läuft.

### Nachtrag 2.5.6/2.5.7: Funkzeit und gemessene Task-Reserven

2.5.5 bestand den Funktions- und CSV-Erhaltungstest mit einzelnen Übertragungswiederholungen, fiel im anschließenden mehrminütigen Vergleich aber erneut aus. Auch die Umstellung von aktivem auf passiven BLE-Empfang nach erfolgreicher Identitätserkennung in 2.5.6 genügte allein nicht; der passive Empfang lieferte dabei weiterhin neue Govee-Messwerte an die SD-Aufzeichnung. Die zusätzliche Diagnose enthält jetzt den WLAN-Abbruchgrund und die kleinste gemessene freie Stack-Reserve der vier Anwendungstasks. Ein späterer Abbruch wurde als SDK-Grund 7 (`WIFI_REASON_NOT_ASSOCED`) gemeldet; das beweist für sich genommen keine Ursache der vorangegangenen Übertragungsfehler.

2.5.7 begrenzt das BLE-Empfangsfenster auf 30 ms je 320 ms statt 25 ms je 100 ms. Nach der ersten erkannten Sensoridentität läuft der Empfang passiv mit unveränderten Adresscaches weiter. Der Govee-Task hatte mindestens 4.556 freie Bytes seines bisherigen 6.144-Byte-Stacks; sein Stack ist auf 4.096 Bytes verringert. Der Archiv-Task hatte dagegen unter 700 Bytes freie Reserve und wird ausdrücklich nicht verkleinert. Die automatischen Gateway-Pings sind entfernt; der explizite USB-Test bleibt. HTTP-Senden erhält höchstens 3,5 Sekunden je Schreibvorgang statt einer Sekunde, um auch eine TCP-Wiederholung zuzulassen; WebSocket- und Header-Lesezeitgrenzen bleiben unabhängig begrenzt. Private Kompilierung und App-Flash erfolgreich, echte Mess- und Diagnoseframes erneut als JSON geprüft. Mehrminütiger Geräte-/Verlaufsvergleich läuft; keine Behebung sämtlicher Ausfälle zugesichert.


### Regressionseingrenzung 05.12.2026: Vergleich und Archiv-Metadaten

Der Hinweis auf das Update vom 04.12. führte zu zwei getrennten Vergleichsständen bei unverändertem physischem Aufbau. Die frühere 2.3.5 wurde privat mit einer vorgeschalteten Sperre sämtlicher POST-Anfragen geprüft; sie erhielt weder einen neuen Besitzer-Schlüssel noch eine offene Administration. Nach 30 Sekunden Anlauf beantwortete sie 19 von 22 Statusproben im sechsminütigen Test. Die erste 2.4-Fassung aus `e719c57` beantwortete alle 24 Statusproben desselben Zeitrasters, davon 22 nach der Anlaufphase. Einzelne andere Transfers waren langsam oder mussten wiederholt werden. Die verwendeten Access Points wurden in diesen alten Statusformaten nicht aufgezeichnet. Der Vergleich belegt daher keine vollständige Funkgleichheit und keine langfristige Ausfallsicherheit, zeigt aber einen deutlich besseren Ausgangsstand. Das vorhandene Passwort wurde von 2.4 erkannt.

2.5.8 gab den SD-Arbeitsbereich und den bislang ständig belegten Task nach der Aufbereitung frei; auch dieser Kandidat fiel später aus. 2.5.9 nahm die AP-Suchänderungen zurück, 2.5.10 zusätzlich BLE-Start und Scanparameter. Daraus folgte keine verlässliche Behebung. In 2.5.10 lieferte die USB-Ausgabe erstmals einen konkreten C++-Absturz: `operator new` / `std::vector<BootSource>::push_back` / `archive_view::scanBoots`. Der byteweise nutzbare interne Speicher war knapp und fragmentiert. Das ist ein belegter Fehler des neuen Archivcodes, kein Beweis der Ursache jeder vorherigen Netzwerkunterbrechung.

2.5.11 ersetzt ungesicherte wachsende Metadatencontainer durch kleine, fallible Listen und sortierte Einträge. Neue Daten werden erst nach einem vollständigen Scan veröffentlicht; ein fehlgeschlagener Versuch erhält den bisherigen Stand. Zugehörige Zeitanker werden unmittelbar beim jeweiligen Start-CSV eingelesen. Ein 4-KiB-Task liest nur die Dateiliste; die Tagesaufbereitung behält wegen gemessener Stackreserve 8 KiB. Der Arbeitsbereich wird erst für einen Tagesauftrag angelegt. Startbedingungen lassen Reserven für Netzwerkpakete; Speicherdruck unterbricht einen Auftrag. Betroffen sind nur wiederherstellbare Ansichtsdateien, keine Original-CSV. Tests prüfen verweigerte Speicherreservierungen, unveränderte veröffentlichte Daten, Sortierung und Zeitanker mit ungültigen Werten/Überlauf.

Lokale native Tests und JavaScript-/Auth-Prüfungen bestanden. 2.5.11 wurde gebaut und per App-Flash geprüft: komplette Website in acht Teilen, historische Kesselmessungen ohne Live-Optolink, gültige Mess-/Diagnose-WebSocket-Nachrichten, bytegleicher Originaltag und alle 1.554 zuvor gesicherten Raum-Messpunkte. Passwortstatus, gespeicherte Offsets und Öl-Durchsatz waren lesend bestätigt. Im frisch geladenen Browser erschienen sieben gespeicherte Kurven und Tageszähler. Anschließend fielen nach etwa drei Minuten erneut Anfragen aus; ein weiterer Archivabruf scheiterte. 2.5.11 gilt ausdrücklich nicht als Behebung der Erreichbarkeit.

2.5.12 stellt für den nächsten Vergleich den ursprünglichen SDK-Request-Ablauf ohne selbst implementierte HTTP-Wiederverwendung sowie dessen Sendezeitbudget wieder her. Die Begrenzung leerer Vorabverbindungen und die begrenzte Ausgabe von Chunk-Antworten bleiben erhalten. Funkparameter entsprechen weiterhin dem Ausgangsstand. Build und App-Flash erfolgreich; mehrminütige Geräteprüfung läuft. Die erste 2.4-Fassung bleibt als privater Rückfallstand verfügbar. Keine SD-Formatierung, keine Löschung der Messdateien, kein Passwort-Reset und keine Änderung der Heizungsregelung.


### Ergebnis 2.5.12 und Rückfall auf 2.4.0

Auch 2.5.12 bestand den längeren Test nicht. Die acht Website-Teile und historische Kesselwerte waren zunächst abrufbar. Beim anschließenden vollständigen Raumverlaufsabruf wurde die Antwort jedoch unvollständig; Wiederholungen und Statusproben fielen danach aus. Von 13 Statusproben beantwortete der Kandidat zehn, die letzten drei scheiterten. Das Zurücknehmen der HTTP-Wiederverwendung belegt daher keine ausreichende Behebung. Der strenge Speicher-Startschutz kann zudem neue Indexaufträge zurückstellen; die vollständige Aufbereitung des neuesten Tages wurde nicht erfolgreich bestätigt.

Das Gerät wurde per App-Flash mit überprüfter Prüfsumme wieder auf die erste 2.4.0-Fassung aus `e719c57` zurückgesetzt. Die vollständige Website wurde neu geladen; Live-WebSocket, Govee-Messwerte und sieben ausgewählte historische Kurven waren wieder sichtbar. Die ältere Tagesansicht verwendet wieder ihre bisherige UTC-Auswahl und das langsamere Laden der Rohdateien. Die neuen Berliner Tagesgrenzen und die Indexbeschleunigung sind im Rückfallstand nicht enthalten. Die neue Archivimplementierung bleibt ausschließlich im Entwicklungsentwurf. Die Wiederherstellung löscht weder Passwort noch ursprüngliche SD-/Flash-Messdateien. Eine erneute mehrminütige Geräte- und Datenerhaltprüfung wird separat erfasst; langfristige Ausfallsicherheit bleibt offen.
