# Heizungsmonitor

Stand 28.11.2026. Statuswerte sind Backlog, Planned, In Progress, Testing, Done und Blocked.

| Phase | Priorität | Aufgabe | Status | Abhängigkeit und Prüfung |
| --- | --- | --- | --- | --- |
| 0 | Hoch | Bestand und Sicherung | Done | Version 2.2.2, COM6, SD verfügbar, am PC keine KW-Antworten |
| 1 | Hoch | Datenpunktfilter und Entfernung Abgas | Testing | Profilbasierte Unterstützung, externe Fühler immer erhalten, Historie erhalten |
| 1 | Hoch | Wartungsbereich und Formatierbestätigung | Testing | Formatierung auf echter Karte ist von allen Tests ausgeschlossen |
| 1 | Hoch | Gespeicherte aufklappbare Bereiche | Done | Desktop, Mobilansicht und Neuladen prüfen |
| 2 | Hoch | Kurvenkategorien und Zeiträume | Testing | Bestehenden SD-Loader und Canvas-Darstellung erweitern |
| 2 | Hoch | Frei wählbarer Zeitraum | Testing | Zeitzone und Grenzen prüfen |
| 2 | Niedrig | Interaktiver Zoom | Backlog | Nach stabiler Zeitraumauswahl bewerten |
| 3 | Hoch | Codiersuche, Kategorien, Details | Testing | Zentrale Dokumentationsdaten, bestehende Leseabfrage erhalten |
| 3 | Hoch | Verifizierte Werkvorgaben und Optionen | Testing | KW2-Serviceanleitung, unbekannte Angaben kennzeichnen |
| 4 | Mittel | Vorbereitete Heizungssteuerung | Planned | Werte lesen, Entwürfe, Bestätigung und serverseitige Sperre |
| 4 | Hoch | Reale authentifizierte Schreibvorgänge | Blocked | Ausdrückliche Freigabe für Hardwaretests und Nachweis stabiler Kommunikation erforderlich |
| 5 | Mittel | Vorbereiteter Expertenmodus | Planned | Positivliste, Grenzen und simulationsbasierte Prüfung |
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
