# Heizungsmonitor

Stand 28.11.2026. Statuswerte sind Backlog, Planned, In Progress, Testing, Done und Blocked.

| Phase | Priorität | Aufgabe | Status | Abhängigkeit und Prüfung |
| --- | --- | --- | --- | --- |
| 0 | Hoch | Bestand und Sicherung | Done | Version 2.2.2, COM6, SD verfügbar, am PC keine KW-Antworten |
| 1 | Hoch | Datenpunktfilter und Entfernung Abgas | Testing | Profilbasierte Unterstützung, externe Fühler immer erhalten, Historie erhalten |
| 1 | Hoch | Wartungsbereich und Formatierbestätigung | Testing | Formatierung auf echter Karte ist von allen Tests ausgeschlossen |
| 1 | Hoch | Gespeicherte aufklappbare Bereiche | Done | Desktop, Mobilansicht und Neuladen prüfen |
| 2 | Hoch | Kurvenkategorien und Zeiträume | Planned | Bestehenden SD-Loader und Canvas-Darstellung erweitern |
| 2 | Hoch | Frei wählbarer Zeitraum | Planned | Zeitzone und Grenzen prüfen |
| 2 | Niedrig | Interaktiver Zoom | Backlog | Nach stabiler Zeitraumauswahl bewerten |
| 3 | Hoch | Codiersuche, Kategorien, Details | Planned | Zentrale Dokumentationsdaten, bestehende Leseabfrage erhalten |
| 3 | Hoch | Verifizierte Werkvorgaben und Optionen | Planned | KW2-Serviceanleitung, unbekannte Angaben kennzeichnen |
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
