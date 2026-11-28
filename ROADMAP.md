# Entwicklungsroadmap für den KW2-Heizungsmonitor

**Stand 28.11.2026 · 17 geplant · 0 in Arbeit · 0 erledigt**

Die Aufgaben betreffen das lokale Webdashboard im Ordner [Heizungsmonitor](Heizungsmonitor/). Seine Optolink-Abfrage liest Heizungsdaten. Die separate ESPHome-Firmware im selben Repository kann laut [Projektbeschreibung](README.md) bereits das normale Raumsoll von Heizkreis 2 schreiben. Für den eigenständigen Heizungsmonitor ist die Bedienung über die Website ein langfristiges Ziel.

**Ausgangspunkt in Version 2.2.2.** Codierstände lassen sich bereits lesen und auf SD sichern. Der Katalog enthält profilabhängige Werkangaben. Nr. 05–07 und 17 bauen darauf auf. [Betriebsanleitung](Heizungsmonitor/BETRIEB-2.1.md)

Das Diagramm bietet bereits feste Zeiträume von 15 Minuten bis zu einem Jahr und die Auswahl eines einzelnen SD-Tages. Nr. 15 ergänzt vor allem die Zwischenstufen und einen frei wählbaren Ausschnitt mit Uhrzeiten. [SD-Verlauf und Zeitfenster](Heizungsmonitor/SD-ARCHIV.md)

## Geplant

### Messwerte und SD-Wartung

| Nr. | Aufgabe | Woran die Umsetzung erkennbar ist |
| --- | --- | --- |
| 01 | Abgastemperatur ausblenden | An der vorgesehenen Anlage ist kein Abgassensor verbaut. Die Temperatur entfällt in den Live-Daten und der Kurvenauswahl. Vorhandene Messdateien bleiben lesbar. |
| 02 | Abgassensor-Status ausblenden | Auch die Statusanzeige entfällt in den Live-Daten und der Kurvenauswahl. Die Diagnose anderer Sensoren bleibt verfügbar. |
| 03 | Messwerte nach Geräteprofil filtern | Nach erfolgreicher Geräteerkennung erscheinen nur unterstützte Heizungsdatenpunkte. Ein vorübergehender Lesefehler wird am betroffenen Wert angezeigt. Govee und externe Rohrfühler bleiben unabhängig vom KW2-Profil sichtbar. Prüfen, welche dauerhaft unpassenden Abfragen entfallen können. |
| 04 | SD-Formatierung in die Wartung verschieben | Ganz unten auf der Seite steht ein zunächst geschlossener Bereich „Wartung“. Die Formatierung warnt vor Datenverlust und behält die ausdrücklichen Bestätigungen bei. Speicherstatus und Export bleiben am bisherigen Platz. |

### Codierungsebene 2 lesen und verstehen

| Nr. | Aufgabe | Woran die Umsetzung erkennbar ist |
| --- | --- | --- |
| 05 | Werkseinstellungen gegenüberstellen | Neben dem ausgelesenen Wert steht die für Geräteversion und Anlagenkonfiguration belegte Werkseinstellung mit Quelle und Seite der Serviceanleitung. Manuelle Referenzwerte sind separat beschriftet. Unbekannte Vorgaben bleiben offen. Ein Filter zeigt Abweichungen. |
| 06 | Codieradressen anklickbar machen | Ein Klick auf eine unterstützte Adresse öffnet eine Detailansicht mit Bezeichnung, aktuellem Wert und Erklärung der Funktion. |
| 07 | Einstellmöglichkeiten erklären | Die Detailansicht erläutert zulässige Werte, Einheit, Schrittweite, Wirkung und Abhängigkeiten. Die aktuelle Option ist markiert. Unklare Zuordnungen sind als solche gekennzeichnet. |
| 17 | Oberfläche der Codierungsebene 2 überarbeiten | Auf Handy und Desktop sind Gerätetyp, Anzahl der Adressen, Abfragestatus und Zeitpunkt der letzten erfolgreichen Abfrage auf einen Blick erkennbar. Suche und Kategorien führen zur gewünschten Adresse. Übersicht und Details sind zunächst rein lesend. |

### Kurvenauswahl und Verlauf

| Nr. | Aufgabe | Woran die Umsetzung erkennbar ist |
| --- | --- | --- |
| 13 | Kurven nach Funktion gruppieren | Einklappbare Gruppen für Raumklima (Govee H5179 mit Temperatur, Feuchte und Batterie), Brenner/Kessel, Heizkreis, Warmwasser/Zirkulation und Außentemperatur bündeln die unterstützten Kurven. Jede Gruppe zeigt die Anzahl gewählter Kurven. Leere Gruppen entfallen. Die Farben bleiben je Messreihe gleich, der Browser speichert die Auswahl. |
| 14 | Dashboardbereiche einzeln einklappen | Live-Daten, Verlauf, Codierungsebene 2, Konfigurator, Systemdiagnose, Speicher/Export und Wartung lassen sich über ihre Überschrift bedienen. Beim ersten Besuch sind Live-Daten und Verlauf offen. Danach merkt sich der Browser die Ansicht. Die Aufzeichnung läuft auch bei geschlossenen Bereichen weiter. |
| 15 | Mehr feste und freie Zeiträume anbieten | Schnellwahl für 15 und 30 Minuten, 1, 2, 3, 6, **10**, **12**, 24 und 48 Stunden, 3, 7, 14 und 30 Tage sowie den gesamten Verlauf. Start und Ende sind auch mit Datum und Uhrzeit wählbar. Zeitachse und Abfrage folgen der Auswahl. Spitzen, Brennerwechsel und Messlücken bleiben bei der Verdichtung erkennbar. |
| 16 | Optional im Diagramm zoomen und verschieben | Einen Zeitausschnitt per Maus oder Touch wählen, verschieben und zur Live-Ansicht zurückkehren. Aktualisierungen halten den gewählten Ausschnitt. Feste Zeiträume aus Nr. 15 haben Vorrang, falls Zoomen die Aufzeichnung oder den ESP32 belastet. |

### Heizungssteuerung über die Website · langfristig

Die Freigabebedingungen für diese fünf Aufgaben stehen im Abschnitt [Schreibzugriff](#schreibzugriff).

| Nr. | Aufgabe | Geplanter Umfang |
| --- | --- | --- |
| 08 | Raum-Solltemperatur einstellen | Normale und reduzierte Solltemperatur für den eindeutig erkannten Heizkreis getrennt anzeigen und gezielt ändern. |
| 09 | Warmwasser-Solltemperatur einstellen | Den aktuellen Speicher-Sollwert lesen, den neuen Wert bestätigen und die Übernahme anzeigen. |
| 10 | Neigung der Heizkennlinie ändern | Die Neigung für den ausgewählten Heizkreis mit der dokumentierten Schrittweite einstellen. |
| 11 | Niveau der Heizkennlinie ändern | Die Parallelverschiebung getrennt von der Neigung einstellen und den zurückgelesenen Wert anzeigen. |
| 12 | Einzelne Codieradressen ändern | Zuletzt umsetzen. Nur einzeln freigegebene Adressen erhalten in ihrer Detailansicht eine Änderungsmöglichkeit im gesonderten Expertenmodus. |

## In Arbeit

Für keine der 17 Aufgaben ist ein Arbeitsbeginn bestätigt.

## Erledigt

Für keine der 17 Aufgaben ist die Umsetzung mit einer Prüfung belegt.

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
