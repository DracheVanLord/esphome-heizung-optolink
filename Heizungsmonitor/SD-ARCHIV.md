# SD-Verlauf und Analyse-JSON ab Firmware 2.2

## Messwerte auf der Website

Ab 2.5.1 wird die Kurvenauswahl aus dem mitgelieferten Datenpunktkatalog aufgebaut. Eine fehlende Live-Verbindung oder ein Wechsel des erkannten Geräteprofils entfernt keine historischen Kurven. Das zusätzliche Raumarchiv wird getrennt im Hintergrund geladen; sein Ausfall blockiert keine Heizungsverläufe. Die oberen Messwertkarten zeigen weiterhin aktuelle Werte und verwenden keine alten SD-Werte als vermeintliche Live-Messung.

Eine neue Zeitraum-Auswahl bricht noch laufende Hintergrundabrufe für Zusatzarchive ab. Fehlerhafte Zählersummen werden auf den drei Summenkarten kenntlich gemacht; die Kurven werden trotzdem angefordert. Aktive Leseantworten schützen ihren Index gegen gleichzeitigen Neuaufbau. Der Hintergrundtask gibt nicht mehr benötigte Statistikfelder frei und sortiert ungeordnete Zählerwerte stundenweise mit etwa 3 KiB Zwischenspeicher statt eines vollständigen Tages im RAM. Mehr als 256 Zählerwerte derselben Größe in einer Stunde werden als unvollständig auswertbar gekennzeichnet; die Rohmessungen bleiben erhalten. Die kompakte Zählerantwort wird vollständig aufgebaut, bevor eine erfolgreiche JSON-Antwort beginnt.

Die Hauptansicht fordert HTTP-Daten nacheinander an und wartet dabei auch auf den vollständigen Antwortinhalt. Das begrenzt gleichzeitig reservierte TCP-Puffer beim Start und während der SD-Aufbereitung; WebSocket-Livedaten laufen unabhängig weiter. Abgebrochene und fehlgeschlagene Abrufe geben die Warteschlange wieder frei.

Die erste lokale Seitenantwort bleibt auch ohne gzip unter 6 KiB. Danach rekonstruiert der Browser die vollständige kompilierte HTML-/CSS-/JavaScript-Ansicht aus begrenzten, versionsgebundenen Teilen mit höchstens zwei Wiederholungen bei Übertragungsfehlern. Ein Gesamtlimit beendet einen fehlgeschlagenen Start mit einem manuellen Neuladen-Knopf. Es gibt keinen automatischen Reload-Loop und keine externen Web-Abhängigkeiten. Bei verfügbarer SD-Karte holen die regelmäßigen Govee-Abfragen nur die letzten 128 internen Messpunkte; ältere Messungen kommen über das SD-Archiv. Ohne verfügbare SD-Karte bleibt der vollständige interne Flash-Verlauf der Rückfallweg. Der unveränderte Endpunkt ohne `recent=1` liefert weiterhin den vollständigen internen Verlauf.

Unter **Verlauf & Vergleich → Kurven auswählen** eine oder mehrere Größen auswählen, etwa Kesseltemperatur und Heizungsrücklauf. Das Dashboard ergänzt den SD-Verlauf um aktuelle Werte. Die Original-Tagesdateien verwenden weiterhin UTC. **Einzelnen Tag anzeigen (Berlin)** wählt ab Version 2.5 den Berliner Kalendertag von 00:00 bis zum nächsten Tagesbeginn, Ende ausgeschlossen. Auf der Achse steht entsprechend 00:00 bis 23:59. An Zeitumstellungstagen umfasst der Tag 23 beziehungsweise 25 Stunden. Dafür können Abschnitte aus zwei UTC-Dateien benötigt werden. **Zur Live-Ansicht** schaltet zurück. CSV-Download und Analyse-Export behalten ihre ausdrücklich bezeichneten UTC-Grenzen.

Ab Version 2.5 baut der ESP bei Bedarf im Hintergrund einen abgeleiteten Leseindex unter `/logs/.view-v1/` auf. Die erste Aufbereitung eines alten Tages benötigt Zeit und wird mit Fortschritt angezeigt. Danach werden Zählerstände und Stunden-/Tageszusammenfassungen direkt wiederverwendet; kurze Verläufe verwenden kompakte Messpunktblöcke. Der Browser speichert unveränderliche, versionsgebundene Leseantworten lokal zwischen. Die Original-CSV-Dateien bleiben die Grundlage; die Indexdateien sind kein zusätzlicher Messdaten-Export.

Zeitraum-Summen werden vor den Kurven angefordert. Eine neue Auswahl blendet alte Summen aus, bis die neue Berechnungsgrundlage vollständig ist. Abgebrochene oder verspätete Antworten dürfen eine neuere Auswahl nicht überschreiben. Die Achse bleibt beim gewählten Zeitraum; tatsächliche Messlücken werden gesondert bezeichnet. Bei großen Zeiträumen werden Mittelwerte nach der ursprünglichen Messanzahl gewichtet, einschließlich Min/Max. Beobachtete Schaltwechsel und Zählerabfälle bleiben erhalten. Startdateien mit einem gültigen Zeitanker werden bei der Index-Erstellung eingeordnet; unbekannte Startzeiten werden nicht erfunden.

Ab Version 2.2.2 fasst die Darstellung Messwerte zeitabhängig zusammen. 15 Minuten und die letzte Stunde verwenden Minutenfenster, der Tag fünf Minuten, die Woche 30 Minuten, 30 Tage drei Stunden und das Jahr einen Tag. Numerische Größen zeigen den Mittelwert, Zähler und Schaltzustände den letzten Wert. Der Analyse-Export enthält die vorhandenen Einzelwerte in ihrer gespeicherten Auflösung.

## JSON für eine Auswertung herunterladen

1. **Speicher & Export → Analyse als JSON** öffnen.
2. **Letzte 365 Tage**, **Voriges Kalenderjahr (UTC)** oder **Datum von/bis (UTC)** wählen. Beim freien Datum ist der gewählte Endtag eingeschlossen.
3. **Analyse-JSON herunterladen** drücken. Den Tab bis zur Fertigmeldung geöffnet lassen. Der Browser holt die Dateien in kleinen Abschnitten. Große Jahresarchive brauchen entsprechend Zeit und lokalen Speicher.

Das JSON-Format `kw2-heating-archive/1` dokumentiert den Zeitraum mit eingeschlossenem Anfang und ausgeschlossenem Ende. Die Datei beschreibt Spalten, Adressen, Einheiten und Datenquellen selbst.

| Inhalt | Verwendung |
| --- | --- |
| `measurement_files` | Messungen und Ereignisse mit UTC-Zeit, Quelle, Schlüssel, Wert, Einheit und gegebenenfalls Sekunden seit dem Einschalten. Die Quelldatei steht am Anfang jeder Gruppe. |
| `metric_dictionary` | Zuordnung der Datenpunkte, beispielsweise `0x0802` zur Kesseltemperatur und `0x5502` zum Kesselsollwert. |
| `sd_room_backup` | Zusätzliche ältere Raumwerte aus dem auf SD gesicherten Flash-Verlauf. Gleiche Zeitpunkte und Messgrößen aus den Hauptdateien haben Vorrang. |
| `settings.last_observations_before_range` | Letzter gültiger Wert je Codieradresse und Geräteprofil vor dem Exportbeginn, mit tatsächlichem Auslesezeitpunkt. |
| `settings.snapshots` und `settings.observed_changes` | Gesicherte Auslesungen sowie Unterschiede mit dem letzten Zeitpunkt des alten Wertes und dem ersten Zeitpunkt des neuen Wertes. |
| `coding_dictionary` und `manual_reference_settings` | Bedeutung, dokumentierte Werkangaben und manuelle Referenzen. Ein Referenzwert allein belegt keine aktive Einstellung. |

Unter **Codierungsebene 2** zuerst **Aktuelle Codierungen lesen** und nach Abschluss **Stand auf SD sichern** wählen. Über **Codierstand anzeigen** lassen sich die gespeicherten Stände wieder öffnen. Für die Auswertung einer Änderung möglichst kurz davor und danach je einen vollständigen Stand speichern. Brennerfreigabe, Starts, Laufzeit, Soll- und Isttemperatur sowie Außentemperatur erlauben den zeitlichen Vergleich. Mehrere Änderungen zwischen zwei Auslesungen können unbemerkt bleiben.

Bei **Fühlerkalibrierung** dokumentieren neue Messungen den angewendeten Offset zum Messzeitpunkt. Eine Änderung über das Dashboard erzeugt zusätzlich ein Konfigurationsereignis. Ein ausdrücklich gespeicherter Öl-Durchsatz gilt auf dem ESP und wird als Schätzannahme in l/h protokolliert. Alte Messdaten bleiben in ihrer ursprünglichen Form.

Messungen vor der ersten Uhrzeitsynchronisation behalten ihre Startnummer und ihre Laufzeit. Sobald derselbe Start eine gültige Uhrzeit und eine verfügbare SD-Karte hat, speichert die Firmware einen Zeitanker. Rekonstruierte Zeitangaben sind im Export als `reconstructed_from_boot_anchor` markiert. Startdateien ohne Zeitanker stehen separat als `unassigned_boot` mit leerer UTC-Zeit. Sie können außerhalb des gewählten Zeitraums liegen. Lücken bleiben sichtbar. Ein tatsächlicher Datenverlust bei fehlender SD oder voller Warteschlange lässt sich durch einen späteren Export nicht beheben.


## Korrektur mit Version 2.2.1

Die erkannte Kombination 2098/0002 nutzt den frühen KW2-Katalog mit 116 belegten Codieradressen. Die Varianten 01.04, 01.05 und 01.06–01.0F verwenden ihre jeweiligen Registerlisten. Der Status nennt nun den tatsächlich erkannten Typ, eine laufende Abfrage, einen Timeout oder einen fehlenden Katalog. Werkvorgaben aus der bisherigen _6-Tabelle werden bei anderen Varianten ausgelassen. Gesicherte Stände und Exporte enthalten den ausgewählten Profilnamen.

Quelle der Registerzuordnung und Datenbreiten ist [ViessData21, DP_Listen_2.zip](https://github.com/philippoo66/ViessData21/blob/master/DP_Listen_2.zip). Die Gerätezuordnung ist unter [DataPoints.txt](https://github.com/philippoo66/ViessData21/blob/master/DataPoints.txt) beschrieben. Die Kombination 2098/0002 wurde am Gerät gelesen und ist auch in einem [früheren KW2-Erfahrungsbericht](https://forum.fhem.de/index.php?topic=11874.15) dokumentiert.

Ölverbrauch laut Regelung wird als Treppenkurve gezeichnet. Die Verbindungen berücksichtigen das normale 30-Minuten-Abfrageintervall. Bei einer Zählerrücksetzung beginnt ein neuer Linienabschnitt. Die Werte bleiben auf die tatsächlichen Messzeitpunkte begrenzt.

Die Abgastemperatur stammt aus 0x0808 (Rohwert geteilt durch zehn). Vor Anzeige und neuer Aufzeichnung prüft die Firmware zusätzlich den dokumentierten Status des Sensors an Anschluss 15 über 0x083E. Status 0 bedeutet OK, 1 Kurzschluss, 2 Unterbrechung, 3–5 Referenzfehler und 6 nicht vorhanden. Ein noch fehlender Status erscheint als ungeklärt. Frühere Temperaturmessungen auf der Karte bleiben in ihrem ursprünglichen Zustand.


Über dem Diagramm zeigen drei Karten die Zunahme von Brennerstarts, Brennerstunden und Ölverbrauch laut Regelung im ausgewählten Zeitraum. Als Ausgangspunkt dient der letzte verfügbare Zählerstand am Anfang des Bereichs, ersatzweise der erste innerhalb des Bereichs. Die tatsächlich verwendeten Messzeiten stehen darunter. Fehlende Randmessungen werden als Teilzeitraum gekennzeichnet. Bei einem fallenden Zähler werden nur die positiven Abschnitte summiert und der Zählerabfall angezeigt. Ein solcher Abfall kann eine Rücksetzung oder einen ungültigen historischen Wert bedeuten.

Bei monotonen Zählern entspricht die Summe der Differenz aus End- und Anfangsstand. Für Rücksetzungen werden die beobachteten positiven Teilabschnitte addiert. Die Brennerstunden-Zunahme wird zusätzlich gegen die vergangene Zeit geprüft; eine physikalisch unmögliche Zunahme wird ausgelassen und kenntlich gemacht. Ein letzter Messwert einige Minuten vor Mitternacht wird als tatsächlicher Messzeitpunkt ausgewiesen; es wird kein exakter Mitternachtswert erfunden.

**Öl geschätzt seit Erfassungsbeginn** verwendet ab 2.5 die dauerhaft gespeicherten Brennerstunden-Zunahmen von der SD-Karte, ergänzt um einen gültigen neueren Live-Stand. Die Berechnungsbasis hängt damit nicht vom kurzen RAM-Verlauf oder einem Browser-Neuladen ab. Eine Schätzung erscheint erst mit auswertbaren Brennerstunden und einem ausdrücklich auf dem ESP gespeicherten Durchsatz. Ein Browser-Standardwert ersetzt keine gespeicherte Annahme. Der aktuelle Durchsatz wird auf den gesamten ausgewerteten Zeitraum angewendet; Änderungen berechnen diese Schätzung neu. Die mit Zeitstempeln gespeicherten früheren Durchsatz-Annahmen bleiben im Analyse-Export erhalten. Diese Schätzung und **Ölverbrauch laut Regelung** sind getrennte Größen; eine rechnerische Prüfung ersetzt keinen Praxistest an der angeschlossenen Heizung.

Die Liniengrenzen berücksichtigen nun bei allen Datenpunkten das Abfrageintervall. Sollwerte, Einstellungen, Betriebsarten, Pumpen und Zähler werden als Treppenlinien dargestellt. Numerische Temperaturen verbinden benachbarte Messpunkte. Eine konstante Einzelgröße wie 60 °C erhält eine Skala mit Abstand in beide Richtungen. A1 bezeichnet den direkten Heizkreis, M2 den Mischerkreis. Ein unbenutzter Kreis kann trotzdem ein auslesbares Register haben.


## Darstellung ab Version 2.2.2

Beim Hover erscheint für jede ausgewählte Kurve der nächstgelegene vorhandene Anzeigewert. Die zusätzliche Zeile nennt den tatsächlichen Messzeitpunkt oder den Zeitraum der gemittelten Messungen. Bei unterschiedlichen Abfrageintervallen bleiben damit beispielsweise Raumtemperatur und gedämpfte Außentemperatur gemeinsam ablesbar. Längere echte Datenlücken bleiben in den Linien erkennbar.

Die Ölkurve zeigt den jüngsten Abschnitt ab einem fallenden Zählerstand. Die Skala passt sich an dessen Werte an. Ein Hinweis nennt den Beginn dieses Abschnitts. Die Zeitraum-Summen werten weiterhin alle gespeicherten Abschnitte aus und kennzeichnen Zählerabfälle. Im alten Protokoll steht einmal 84.215,0469 l, bevor der Zähler um 326 l weiterläuft. Der hohe Wert entspricht exakt der bisherigen Float-Dekodierung von 05 05 05 05. Die Firmware erkennt künftig ausschließlich aus 05-Bytes bestehende Mehrbyte-Antworten als gestörte Synchronisation, wenn die Bytes über mehr als 100 ms verteilt empfangen werden. Ein zügig eingelesener regulärer Zählerwert mit denselben Datenbytes bleibt zulässig. Historische Rohdaten und JSON-Export behalten die gespeicherten Werte.


In der Jahresansicht ist jedes Temperaturfenster ein Berliner Kalendertag. Der Tagesmittelwert verwendet alle vorhandenen Messungen des Tages. Bereits stündlich zusammengefasste Daten werden dabei nach ihrer ursprünglichen Messanzahl gewichtet. Tage mit Messlücken erhalten einen gemeinsamen Tagesmittelwert und einen Lückenhinweis im Hover. Fehlt ein ganzer Tag, wird dafür kein Messwert erzeugt. Der Hover nennt das Datum einschließlich Jahr und die einbezogene Messanzahl. Zähler und Zustände behalten den letzten vorhandenen Stand des Tages.

## Aktualisierung über Mitternacht ab Version 2.7.5

Die Tagesliste prüft vor jeder Antwort die vorhandenen CSV-Dateien des aktuellen UTC-Tages und der beiden vorherigen Tage direkt auf der SD-Karte. Dabei werden neue Tage und gewachsene Dateigrößen übernommen. Auch beim Abschluss eines Verzeichnisscans wird dieser Abgleich durchgeführt. So bleiben neue Messungen nach Mitternacht im Verlauf sichtbar, während der ESP ohne Neustart weiterläuft. Die Prüfung liest nur die Dateigrößen. Fehlende Dateien werden nicht als vorhandene Messdaten ausgegeben.

Am 17.12.2026 enthielt die vom Gerät gelieferte Tagesliste den 17. Dezember nicht, obwohl dessen Messdaten direkt lesbar waren. Der Website-Ladeweg las mit dieser Liste nur die erste lokale Stunde des Tages. Mit einer im Test ergänzten Tagesliste las derselbe Code 906 Kesseltemperaturen seit Mitternacht bis 16:13 Uhr, mit höchstens 171 Sekunden Abstand. Govee und der zweite Kabelfühler waren ebenfalls lesbar. Das belegt einen Fehler bei der Auswahl der Archivtage. Ein Test für veraltete Tageslisten, neue Tage, Dateiwachstum und fehlgeschlagene Speicherreservierung ist in `tests/archive_metadata.cpp` enthalten.
