# Heizungsmonitor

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

Die zusätzliche HTTP-Korrektur folgt als eigener Commit. Öffentliche Quellen wurden auf lokale WLAN-Secrets, privaten Wartungsschlüssel und Build-Dateien geprüft; diese sind nicht enthalten. Die seit Entwicklungsbeginn zusätzlich im Fork veröffentlichten Roadmap-Änderungen werden beim Zusammenführen erhalten. Es erfolgt kein Force-Push.
