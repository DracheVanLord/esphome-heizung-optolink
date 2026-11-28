# Heizungssteuerung und Schreibsperre

Stand: Version 2.3.5, 28.11.2026.

Es gibt in dieser Firmware keinen aktivierbaren Hardware-Schreibpfad. Auch ein Besitzer-Schlüssel, ein HTTP-Parameter oder ein NVS-Eintrag kann die Sperre nicht aufheben. `/api/control/apply` antwortet nach Authentifizierung immer mit HTTP 423. Die Optolink-Aufgabe versendet weiterhin ausschließlich Lesebefehle. Die Positivliste in `control_policy.h` gilt nur für die Prüfung von Entwürfen.

## Normale Entwürfe

| Schlüssel | Adresse | Dokumentiertes Format | Vorschaugrenze |
| --- | --- | --- | --- |
| normal_a1 | 0x2306 | Ein unsigned Byte, °C | 3–37, Schritt 1 |
| reduced_a1 | 0x2307 | Ein unsigned Byte, °C | 3–37, Schritt 1 |
| normal_m2 | 0x3306 | Ein unsigned Byte, °C | 3–37, Schritt 1 |
| reduced_m2 | 0x3307 | Ein unsigned Byte, °C | 3–37, Schritt 1 |
| hot_water | 0x6300 | Ein unsigned Byte, °C | 10–60, Schritt 1 |
| slope_m2 | 0x3305 | Ein Byte, Rohwert /10 | 0,2–3,5, Schritt 0,1 |
| level_m2 | 0x3304 | Ein vorzeichenbehaftetes Byte, K | −13–40, Schritt 1 |

Diese Datenbankgrenzen ersetzen weder die geräteabhängige Begrenzung der Fernbedienung E1 noch die Warmwasserbegrenzung 56 oder Anlagenbegrenzungen. Die Vorschau begrenzt Warmwasser konservativ auf 60 °C. Vor einer echten Freigabe müssen diese Abhängigkeiten aus frisch gelesenen Werten geprüft werden. Eine errechnete Heizkennlinie wird nicht als verifiziert ausgegeben.

## Expertenentwurf

Nur `circ_interval` / 0x6773 / Codierung 73 ist zusätzlich für die Simulation vorbereitet: unsigned Byte, Rohwert 0–7, ganzzahlig. Quelle für die Bedeutung ist Seite 100 der KW2-Anleitung. Vor einer Simulation sind Besitzer-Schlüssel, SIMULIEREN und die zusätzliche Expertenbestätigung EXPERTE erforderlich. Der aktuelle Wert wird nur aus einem höchstens 30 Minuten alten bestätigten Codier-Lesestand übernommen. Eine manuelle Referenz wird niemals als aktueller Wert verwendet.

Auch diese Adresse ist **nicht** für reale Schreibvorgänge freigegeben. Die folgende vollständige Codierliste dokumentiert die reale Sperre für jeden aktuell vorhandenen Katalogeintrag.

## Serverseitiger Schutz

- Ausschließlich HTTP-POST für Vorschau-/Übertragungsrouten; GET löst keine Aktion aus.
- Origin muss der lokalen Dashboard-Adresse entsprechen, eigener Request-Header und zufälliger Besitzer-Schlüssel sind erforderlich. Keine CORS-Freigabe.
- Wartungsschlüssel wird im ESP-NVS gespeichert und nur beim USB-Start ausgegeben. Er wird nicht über die Web-API zurückgeliefert oder im Browser dauerhaft gespeichert.
- Feste Schlüssel, Ganzzahlwert in Zehnteln, Bereich und Schrittweite werden auf dem ESP geprüft. Keine freie Optolink-Adresse als Schreibargument.
- Simulationen werden als `control_sim` protokolliert: Wert ist der angefragte Entwurf, die CSV-Offsetspalte enthält den zuletzt frisch bekannten alten Wert oder bleibt leer. Das Ereignis ist ausdrücklich keine wirksame Einstellungsänderung. Das Analyse-JSON erklärt diese Bedeutung.
- Hintergrundaufzeichnung und lesende Kommunikation laufen unverändert weiter. Entwürfe stehen im Browser getrennt von ausgelesenen Werten.

Die lokale Website verwendet HTTP im privaten WLAN. Der Schlüssel schützt die vorgesehenen Wartungs-/Vorschauaktionen innerhalb dieses Betriebsmodells; er ist kein Ersatz für verschlüsselte externe Fernsteuerung.

## Noch blockierte reale Umsetzung

Vor einer echten Freigabe fehlen: stabile Geräteidentifikation am Aufstellort, genaue Bestätigung von Geräte-/Kesselvariante und Abhängigkeiten, ausdrückliche Hardware-Testfreigabe, koordinierte Transaktion mit frischem Lesen des alten Werts, persistenter Sicherung, einmaligem Schreiben, Rücklesen und Vergleich sowie eindeutiger Fehler-/Änderungsprotokollierung. Bei Fehlern darf nicht unbegrenzt wiederholt werden. Ein kontrolliertes manuelles Zurücksetzen benötigt eine gesonderte Prüfung. Dies ist nicht durch eine simulierte HTTP-Antwort getestet.

Beim Vergleich der Quellen fällt für 0x6762 ein Konflikt auf: vcontrold verwendet zwei Bytes, die KW2-Datenlisten ein Byte. Diese Adresse erhält deshalb keine Schreibvorschau- oder Hardwarefreigabe. Sicherheitsbegrenzungen, Brennerfunktionen, Frostschutz, Geräte-Reset und unbekannte Codierungen bleiben gesperrt.

## Quellen

- [KW2-Serviceanleitung 5851 296, 9/2002](https://www.intec-heizung.de/media/pdf/25/11/3c/Viessmann-Vitotronic-200-KW2-Montage-und-Serviceanleitung.pdf), Codierungen Seiten 94–111.
- [vcontrold: Gerätebefehle](https://github.com/openv/vcontrold/blob/master/xml/300/vito.xml), explizite get/set-Sollwertadressen.
- [vcontrold: Einheiten und Protokoll](https://github.com/openv/vcontrold/blob/master/xml/300/vcontrold.xml), UTI, UN, ST und KW2; allgemeines Set-Schema 01 F4. In dieser Firmware wird dieses Schema nicht gesendet.
- [KW2-Datenlisten](https://github.com/philippoo66/ViessData21/blob/master/DP_Listen_2.zip), Zugehörigkeit zu V200KW2, _4, _5 und _6.

Die Quellen bestätigen Dokumentation und allgemeine Implementierungen, keinen erfolgreichen Hardware-Schreibtest an der konkreten Anlage.

## Vollständige reale Codiersperrliste

| Codierung | Adresse | Reale Freigabe | Begründung |
| --- | --- | --- | --- |
| A0 | 0x27A0 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A2 | 0x27A2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A3 | 0x27A3 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A4 | 0x27A4 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A5 | 0x27A5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A6 | 0x27A6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A7 | 0x27A7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A9 | 0x27A9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B0 | 0x27B0 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B2 | 0x27B2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B5 | 0x27B5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B6 | 0x27B6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B7 | 0x27B7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B8 | 0x27B8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B9 | 0x27B9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C0 | 0x27C0 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C1 | 0x27C1 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C2 | 0x27C2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C5 | 0x27C5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C8 | 0x27C8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| D5 | 0x27D5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E1 | 0x27E1 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E2 | 0x27E2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E5 | 0x27E5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E6 | 0x27E6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E7 | 0x27E7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E8 | 0x27E8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E9 | 0x27E9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F2 | 0x27F2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F8 | 0x27F8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F9 | 0x27F9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| FA | 0x27FA | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| FB | 0x27FB | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A0 | 0x37A0 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A2 | 0x37A2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A3 | 0x37A3 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A4 | 0x37A4 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A5 | 0x37A5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A6 | 0x37A6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A7 | 0x37A7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| A9 | 0x37A9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B0 | 0x37B0 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B2 | 0x37B2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B5 | 0x37B5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B6 | 0x37B6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B7 | 0x37B7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B8 | 0x37B8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| B9 | 0x37B9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C0 | 0x37C0 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C1 | 0x37C1 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C2 | 0x37C2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C4 | 0x37C4 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C5 | 0x37C5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C6 | 0x37C6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C7 | 0x37C7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C8 | 0x37C8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| C9 | 0x37C9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| D5 | 0x37D5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E1 | 0x37E1 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E2 | 0x37E2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E5 | 0x37E5 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E6 | 0x37E6 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E7 | 0x37E7 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E8 | 0x37E8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| E9 | 0x37E9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F1 | 0x37F1 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F2 | 0x37F2 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F8 | 0x37F8 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| F9 | 0x37F9 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| FA | 0x37FA | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| FB | 0x37FB | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 02 | 0x5702 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 03 | 0x5703 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 04 | 0x5704 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 05 | 0x5705 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 06 | 0x5706 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 10 | 0x5710 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 11 | 0x5711 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 12 | 0x5712 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 13 | 0x5713 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 15 | 0x5715 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 16 | 0x5716 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 17 | 0x5717 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 18 | 0x5718 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 1A | 0x571A | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 1C | 0x571C | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 1F | 0x571F | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 21 | 0x5721 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 23 | 0x5723 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 24 | 0x5724 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 26 | 0x5726 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 28 | 0x5728 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 29 | 0x5729 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 32 | 0x5732 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 33 | 0x5733 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 55 | 0x6755 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 56 | 0x6756 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 58 | 0x6758 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 59 | 0x6759 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 60 | 0x6760 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 61 | 0x6761 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 62 | 0x6762 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 64 | 0x6764 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 66 | 0x6766 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 67 | 0x6767 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 70 | 0x6770 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 71 | 0x6771 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 72 | 0x6772 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 73 | 0x6773 | Gesperrt | Nur Simulation vorbereitet; reale Transaktion und Testfreigabe fehlen |
| 74 | 0x6774 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 75 | 0x6775 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 00 | 0x7700 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 54 | 0x7754 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 7C | 0x777C | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 7F | 0x777F | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 80 | 0x7780 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 81 | 0x7781 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 82 | 0x7782 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 83 | 0x7783 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 84 | 0x7784 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 85 | 0x7785 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 86 | 0x7786 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 87 | 0x7787 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 88 | 0x7788 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 89 | 0x7789 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 8A | 0x778A | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 8E | 0x778E | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 90 | 0x7790 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 92 | 0x7792 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 93 | 0x7793 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 94 | 0x7794 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 95 | 0x7795 | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
| 9D | 0x779D | Gesperrt | Keine reale Positivlistenfreigabe; Geräte-/Sicherheitsprüfung und Testfreigabe fehlen |
