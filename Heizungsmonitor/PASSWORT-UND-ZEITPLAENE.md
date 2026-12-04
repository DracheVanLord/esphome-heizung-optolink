# Vorbereitung 2.4.0 – Anmeldung und Wochenprogramme

Stand 04.12.2026. **Version 2.5.1 ist auf dem ESP installiert.** Das verschobene USB-Update wurde beim erneuten Anschließen durchgeführt; das vom Besitzer lokal vergebene Passwort war anschließend konfiguriert und blieb über Updates erhalten. Die erste Besitzer-Anmeldung im Browser und weitere Feldtests bleiben offen. Die Fassung bleibt eine Entwicklungsversion ohne Freigabe für Heizungsänderungen. Die folgenden Protokolle beschreiben die jeweiligen früheren Teststände. 2.5.0 setzte die zusätzliche WLAN-Hintergrundsuche aus; 2.5.1 verwendet wieder eine begrenzte Nachsuche mit größerem SDK-Zeitbudget und ausdrücklichem Scan-Abbruch. [SD-Archiv und Öl-Schätzung](SD-ARCHIV.md).

## Was im Quellcode umgesetzt ist

- Gemeinsame Anmeldung statt manuell übertragenem Wartungsschlüssel. Messwerte, Diagramme und Exporte bleiben öffentlich im privaten Netz. Alle 17 POST-Routen sind erfasst; Einstellungen, Kalibrierung, Ölrate, Codierabfragen/-sicherung, SD-Prüfung/-Formatierung und Entwurfsprüfungen verlangen eine Sitzung. Anmeldung und Abschluss einer Passwortprüfung sind besondere, gegen fremde Ursprünge geschützte Einstiegsrouten.
- Passwort anzeigen/verbergen, Abmelden, Passwort ändern, verständliche Fehler und Wiederherstellungshinweis. Kein Standardpasswort. PBKDF2-HMAC-SHA256 über mbedTLS mit 120.000 Iterationen, zufälligem 128-Bit-Salt und 256-Bit-Prüfwert; Speicherung als einzelner versionierter NVS-Datensatz `admin_pwd`. 12–128 UTF-8-Bytes, keine Nullzeichen. Rechenaufwand und Last sind auf dem konkreten Gerät noch zu messen. Hashen läuft in einer eigenen Aufgabe mit niedriger Priorität.
- Höchstens drei flüchtige Sitzungen mit zufälligen 256-Bit-Cookies (`HttpOnly`, `SameSite=Strict`), separatem CSRF-Token, Erneuerung bei Anmeldung, Ablauf nach 20 Minuten ohne administrative Aktion bzw. spätestens acht Stunden. Automatische Messabfragen verlängern Sitzungen nicht. Neustart, Passwortänderung und USB-Recovery melden alle ab. Ab dem fünften Fehlversuch fünf Minuten Wartezeit, sonst mindestens zwei Sekunden; eine Passwortprüfung gleichzeitig. Der Versuchszähler ist RAM-basiert und wird bei Neustart zurückgesetzt.
- Serverseitige Prüfung von Sitzung, CSRF und exakt passendem Origin; fremde Hostnamen werden bei administrativen Anfragen abgewiesen. Keine CORS-Freigabe. Alte Wartungsschlüssel werden nicht mehr akzeptiert und beim Start aus NVS entfernt.
- Lesende Erweiterungen für Betriebsprogramm, Spar-/Partybetrieb und Party-Sollwerte. Getrennte Entwurfsgruppen für Betriebsprogramm, Temperaturen, Sonderbetriebsarten und Heizkennlinie. Kein Brennerzustand wird aus dem Betriebsprogramm erfunden.
- Wochenplanansicht für Heizung (A1 oder M2), Warmwasser und Zirkulation. Sieben Zeitleisten, vier bearbeitbare Phasen, 10-Minuten-Raster, Kopieren auf einzelne Tage/Werktage/Wochenende/alle Tage, lokale Entwürfe, Verwerfen, Plausibilitätsprüfung und Vergleich mit dem zuletzt gelesenen Stand. Orange/Blau/Türkis. Unbekannte Gerätepläne bleiben unbekannt; im ESP gibt es keine Beispielpläne.
- Zeitpläne werden nach bestätigtem Profil automatisch etwa alle 30 Minuten gelesen; eine manuelle Abfrage ist nach Anmeldung möglich. Die bestehenden Messabfragen wechseln sich mit den Planabfragen ab. Codierscan und Planscan laufen nicht gleichzeitig. Fehler bleiben sichtbar; alte Pläne werden nicht als frisch ausgegeben. Planbytes werden mit Beobachtungszeit als `plan_AAAA_pN` / `raw_pair` in die bestehenden CSV-Protokolle eingereiht; die Analyse-JSON erklärt das Byteformat. Einträge vor der Zeitsynchronisation verwenden die vorhandene Start-/Laufzeitzuordnung.

## Passwort einrichten oder vergessen

Erst nach Installation von 2.4:

1. ESP per USB-Datenkabel an Windows anschließen. Serielle Monitore schließen.
2. `Passwort-einrichten.cmd` im Projektordner doppelt anklicken. Falls Python oder `pyserial` fehlen: vorhandene Windows-Installation aus der README verwenden; alternativ `python -m pip install pyserial==3.5`.
3. Im **lokalen Fenster** wirst du ausdrücklich gefragt: „Welches Administrationspasswort möchtest du verwenden?“ USB-Anschluss wählen, Passwort zweimal eingeben und **Erstes Passwort speichern** anklicken. Die Eingabe ist verdeckt und wird direkt über USB übertragen. Keine Eingabe im Chat und kein serieller Monitor erforderlich.
4. Danach auf der Website **Anmelden** wählen. Die normale Bedienung benötigt fortan kein USB.
5. Bei vergessenem Passwort denselben lokalen Dialog öffnen, ein neues Passwort zweimal eingeben und **Passwort vergessen: ersetzen** wählen. Der Dialog bestätigt ausdrücklich den begrenzten Reset. Nur `admin_pwd` wird entfernt; alle Sitzungen werden ungültig. Anschließend wird der neue Prüfwert gespeichert.

Es gibt keinen HTTP-Reset und keine offene Web-Ersteinrichtung. Dadurch kann kein beliebiger WLAN-Teilnehmer ein uninitialisiertes Gerät übernehmen. USB setzt physische Verfügungsgewalt über den ESP voraus. WLAN, Messdateien, Kalibrierungen, Ölrate und Heizungsparameter bleiben beim Recovery erhalten. Bei einem Verbindungsabbruch nach Reset ist das Gerät ohne Adminpasswort und weiterhin gegen administrative Webzugriffe gesperrt; Einrichtung erneut ausführen. Der Dialog überschreibt ein vorhandenes Passwort nur nach ausdrücklicher Recovery-Bestätigung.

## HTTP und HTTPS

ESP32 unterstützt grundsätzlich einen [HTTPS-Server](https://docs.espressif.com/projects/esp-idf/en/v4.4/esp32/api-reference/protocols/esp_https_server.html). Die vorhandene Arduino-WebServer-/WebSocket-Architektur verwendet jedoch HTTP. Zertifikatsvertrauen, zusätzlicher Speicherbedarf, paralleles BLE/SD und WebSocket-TLS wären als eigene Änderung auf dem Gerät zu prüfen. HTTPS wurde hier **nicht** implementiert.

**HTTP verschlüsselt weder Passwort noch Sitzungsdaten.** Ein Teilnehmer mit Zugriff auf den Netzwerkverkehr kann sie mitlesen oder manipulieren. Hashing schützt den gespeicherten Prüfwert, nicht den Transport. Der Cookie hat auf dieser HTTP-Verbindung absichtlich kein `Secure`-Attribut; sonst würde der Browser ihn nicht senden. NVS ist nicht als verschlüsselt konfiguriert; physische Flash-Extraktion ist kein abgewehrter Angreiferfall. Nur im vertrauenswürdigen Heimnetz betreiben, kein Gastnetz-Zugriff, keine Portweiterleitung, kein ungeschützter Internetzugang. Ein Passwort ersetzt diese Netzwerkgrenze nicht. Keine Router-/Firewall-Freigaben wurden eingerichtet.

## Optolink: Belege und Grenzen

Die laufende Regelung hat am 30.11.2026 lesend **0x2098 / 0x0002** gemeldet. Diese Kennung wird vom vorhandenen Profil `V200KW2` erkannt. Für neue Planabfragen gilt dieselbe Profilprüfung; andere Modelle werden nicht freigegeben.

| Funktion | Adresse / Format | Beleg und aktueller Stand |
| --- | --- | --- |
| Betriebsprogramm A1, M2 | 2301, 3301; je 1 Byte | Get in KW-XML; Set dort nur für A1. Die Enum-Liste ordnet **03 und 04** beide H+WW zu, 00 WW, 05 Abschalt; 01/02 RED/NORM sind nicht als reguläre Programmauswahl freigegeben. Gerätebezogene Schreibzuordnung offen. |
| Sparbetrieb | 2302 / 3302; 0/1 | Get für beide, Set in KW-XML nur für A1. OpenV #421 beschreibt Absenkung um 2 K und Rücknahme beim Wechsel in die reduzierte Phase. Kein eigener ESP-Regelalgorithmus. Keine verlässliche Endzeit verfügbar. |
| Party / Partytemperatur | 2303 / 3303; 0/1; 2308 / 3308 je 1 Byte | Get/Set in KW-XML; dessen Temperaturbeschreibung ist sprachlich widersprüchlich. Dauer/Endbedingung nicht aus einem Statusbit ableitbar; Codierungen und Anlagenkonfiguration sind vor Schreibfreigabe zu prüfen. |
| Normales/reduziertes Raumsoll | 2306/2307, 3306/3307; 1 Byte | Bereits lesend vorhanden; vorhandene Entwurfsprüfung bleibt erhalten. Keine neue Schreibfreigabe. |
| Warmwasser, M2-Kennlinie | 6300; 3305 / 3304 | Bestehende Skalierung/Entwurfsprüfung bleibt erhalten. Keine neue Schreibfreigabe. |
| Heizung A1 / M2 | 2000–2030 / 3000–3030 | Montag bis Sonntag, Abstand 8, je 8 Bytes, vier Start-/Endpaare. KW-XML enthält Get/Set für A1, für M2 dort nur Get. |
| Warmwasser | 2100–2130 | Gleiches Tagesformat, Get/Set im KW-XML. Automatik-Umschaltung und Sonderfunktion der vierten Phase sind **nicht** durch die Tagesbytes allein geklärt. |
| Zirkulation | 2200–2230 | Gleiches Tagesformat, Get/Set im KW-XML. Zeitfreigabe, Codierung 73 und tatsächlicher Pumpenstatus sind getrennt. Trinkwasserhygiene nicht aus einem Zeitplan garantieren. |
| Ferien | keine Freigabe | Keine genügend abgesicherte Adress-/Datumszuordnung für die konkrete Version ermittelt. Nicht implementiert. |

Das [maschinell lesbare Beleginventar](data/kw2_control_evidence.json) enthält die einzelnen Get-/Set-Kommandos und den SHA256 der am 30.11.2026 geprüften KW-XML. **Quellenbeleg ist kein bestandener Schreibtest an dieser Anlage.** Keine der neu untersuchten Schreibfunktionen wurde auf dem Gerät verifiziert oder freigeschaltet.

Zeitformat nach vcontrold: Stunde in den oberen fünf Bits, Minuten/10 in den unteren drei Bits; `FF FF` deaktiviert eine Phase, `C0` steht für 24:00. Ungültige Minuten, halbe FF-Paare, Überschneidungen und umgekehrte Phasen werden abgewiesen. Tagesübergreifende Phasen sind in zwei Tage aufzuteilen. Die Daten enthalten lokale Uhrzeiten der Regelung, keine UTC-Timestamps; Sommer-/Winterzeit wird nicht vom ESP durch Schaltbefehle nachgebildet. Konkretes Verhalten in der Umschaltstunde ist noch an der Regelung zu prüfen.

Quellen: [OpenV KW-Datenpunkte](https://github.com/openv/vcontrold/blob/master/xml/kw/vito.xml), [Zeitformat und Konvertierung](https://github.com/openv/vcontrold/blob/master/src/unit.c), [KW-Einheiten](https://github.com/openv/vcontrold/blob/master/xml/kw/vcontrold.xml), [OpenV #421](https://github.com/openv/openv/issues/421), [KW2-Bedienungsanleitung](https://www.manualslib.de/manual/377676/Viessmann-Vitotronic-200-Kw2.html), [KW2-Serviceanleitung 9/2002](https://www.intec-heizung.de/media/pdf/25/11/3c/Viessmann-Vitotronic-200-KW2-Montage-und-Serviceanleitung.pdf). [ViessData21](https://github.com/philippoo66/ViessData21/wiki) ist ein weiterer Rechercheausgangspunkt, lieferte hier keine versionsgenaue zusätzliche Schreibbestätigung.

## Noch keine reale Übertragung

`/api/control/apply` und `/api/schedules/apply` antworten auch nach Anmeldung mit **423**. Codierung 73 bleibt ausschließlich eine Entwurfsprüfung. Sicherheitscodierungen sind nicht beschreibbar. Kein F4-Schreibadapter ist mit dem Produktionsleser verbunden.

`control_transaction.h` bereitet den Ablauf als separat getesteten Transportvertrag vor: frischen Vorzustand lesen, mit dem bestätigten Entwurf vergleichen, Sicherung erfolgreich erstellen, genau einmal schreiben und anschließend zurücklesen. Auch bei verlorener Bestätigung wird der tatsächliche Zustand gelesen; Abweichung, unsichere Bestätigung und Lesefehler werden unterschieden. Kein automatischer Wiederholungs- oder Rücksetzversuch. Der Test verwendet ausschließlich einen Fake-Transport. Produktionsanbindung, persistente Transaktionssicherung und bestätigte Prüfung mehrerer Tage/Teilfehler bleiben offen. Das ist ausdrücklich noch kein funktionierender Wochenplan-Schreibzugriff.

## Prüfung und nächster Hardwaretermin

Bestanden: Firmware-Build, bestehende KW-/SD-/Netzwerk-/Control-Policy-Tests, neue Sitzungs-/Zeitplan-/Transaktionstests, alle 28 Leseadressen mit simulierten seriellen Antworten, Dashboard-JavaScript einschließlich neuer Zeitkodierung und beide SD-Abbruchbestätigungen, Quellenprüfung der 17 POST-Routen. Ein Quellcode-Audit ersetzt keine HTTP-Sicherheitsprüfung auf dem ESP.

Browser-Vorschau auf diesem Windows-PC: 320, 375, 390, 768, 1024, 1440 und 1920 Pixel; bei geöffneten Steuerungs-/Plan-/Codierbereichen kein horizontaler Seitenüberlauf. Temperaturfeld vor/nach Fokus jeweils 46 px hoch und unverändert breit. Bei 320 px Zeitphase geändert und lokal vorgemerkt, Anmeldedialog samt Passwortanzeige/Recovery-Hilfe und Codierdialog bedient. Nur deutlich markierte Testdaten auf 127.0.0.1; kein Gerätezugriff. Echter Smartphone-Browser, Browserzoom, Tastatur-Screenreader-Umfang und länger laufende Gerätesitzungen bleiben offen.

Nächstes Mal: privaten Build mit lokalen WLAN-Zugangsdaten erstellen; Datensicherung; ausschließlich App-Partition aktualisieren (kein Gesamtlöschen); Passwort **vom Besitzer** lokal vergeben; API-Anmeldung/CSRF/Timeout/Lockout/NVS-Persistenz/USB-Recovery und gleichzeitige Messaufzeichnung testen. Danach zunächst Wochenpläne nur lesen und mit dem Display der Vitotronic vergleichen. **Vor jeder realen Teständerung** konkrete Einstellung, Heizkreis, Alt-/Neuwert und Rückleseplan vorlegen und ausdrückliche Zustimmung einholen.


## USB-Update und Geräteprüfung 04.12.2026

Vollständige private 4-MiB-Sicherung erstellt. Partitionstabelle und Hardware-Pins sind identisch; nur App ab 0x10000 geschrieben, Flash-Hash bestätigt. Fühlerkorrekturen und Ölrate erhalten. Alle 63 vorherigen SD-Dateien weiterhin vorhanden und mindestens gleich groß; historischer CSV-Vergleichsdatensatz bytegleich, alle 1.554 zuvor gesicherten Raum-Messpunkte mit identischen Zeitstempeln und Werten erhalten. Kein weiterer Neustart während dieser Prüfung.

Alle 13 geschützten Einstellungs-/Wartungs-POST-Routen ohne Sitzung auf dem echten Gerät geprüft: jeweils HTTP 401, keine Mutation ausgeführt. Website im Browser mit Live-WebSocket und echten Govee-Werten geprüft. SD ist bereit. Beide kabelgebundenen Fühler werden im derzeitigen Aufbau bereits vor dem Update nicht erkannt; kein bestätigtes Optolink-Profil vorhanden. Es wurden keine Heizungsänderungen oder SD-Formatierung ausgeführt.

Der lokale Windows-Dialog zur verdeckten Passwortvergabe ist gestartet. Das Passwort wird ausschließlich durch den Besitzer eingegeben und gespeichert. Kein Standard-/Testpasswort eingerichtet, keine Zugangsdaten ausgegeben. Authentifizierte Login-/CSRF-/Lockout-/Persistenz-/Recovery-Tests bleiben bis zur Passwortvergabe offen. Die weiter oben genannten Schritte für privaten Build, Flash und Datenerhalt sind damit ausgeführt; reale Sensor-/Optolink- und Zeitplantests sowie spätere ausdrücklich bestätigte Schreibtests bleiben offen.


### Passwortvergabe und Persistenz am selben Hardwaretermin

Der Besitzer hat sein Passwort im lokalen Dialog selbst vergeben. Anschließend wurde ausschließlich der Konfigurationsstatus geprüft (kein Lesen von Passwort oder Prüfwert). Nach einem kontrollierten Neustart bestätigen USB-Status und Web-API weiterhin die gespeicherte Passwortkonfiguration ohne Speicherfehler. Version 2.4.0, SD-Einbindung und Fühlerkorrekturen sind ebenfalls erhalten. Die erste Browser-Anmeldung durch den Besitzer sowie authentifizierte Sitzungs-/CSRF-/Lockout- und Recovery-Tests bleiben offen.

### Webserver-Korrektur 2.4.1 am 04.12.2026

Bei der Prüfung brachen große Seitenantworten ab; zeitweise war der ESP trotz laufender Aufzeichnung nicht im LAN erreichbar. Gemessener WLAN-Pegel im aktuellen Aufbau: etwa −76 bis −80 dBm. Eine ausschließlich durch den Webserver verursachte Funkunterbrechung wurde nicht nachgewiesen.

Große feste Antworten über 32 KiB erhalten nun 15 statt 5 Sekunden Gesamtfrist. Einzelne HTTP-Schreibvorgänge erhalten 2,5 statt 1 Sekunde; WebSocket-Schreibvorgänge behalten ihre eigene 250-ms-Frist. Abgebrochene feste Antworten schließen den gemeinsamen Socket ausdrücklich. Alle Fristen bleiben begrenzt. Der private Build bestand und wurde ausschließlich in die App-Partition geschrieben, mit bestätigtem Flash-Hash.

Nach der abschließenden Korrektur wurden zwei gzip-Seitenantworten vollständig geladen und jeweils auf 140.647 Bytes entpackt (2,23 und 3,29 Sekunden). System- und Passwortstatus waren davor und danach erreichbar; kein zusätzlicher Neustart während dieser Abrufe. Version 2.4.1, Passwort konfiguriert ohne Speicherfehler, SD bereit. Das bestätigt diese beiden Abrufe, noch keinen längeren stabilen Betrieb am späteren Standort. Keine Heizungsänderungen oder SD-Formatierung ausgeführt.

Eine spätere Wiederholung brach nach 9.344 von 43.564 komprimierten Bytes ab; auch der integrierte Browser erreichte die Seite bei diesem abschließenden Versuch nicht. Die nachfolgende Systemabfrage antwortete weiter mit unverändertem Startzähler, Version 2.4.1 und SD bereit; Empfang −80 dBm. Die Korrektur hat die sporadisch unvollständigen Übertragungen daher **nicht nachweislich behoben**. Ursache und zuverlässiger Browserbetrieb am vorgesehenen Standort bleiben offen. Passwortstatus ist weiterhin konfiguriert ohne Speicherfehler; die erste Besitzer-Anmeldung ist nicht geprüft.

### Access-Point-Auswahl 2.4.2 am 04.12.2026

Der Besitzer berichtete mehrere Access Points mit demselben WLAN-Namen und die Verbindung zum entfernten Keller-AP. Das verwendete Arduino-Framework startet standardmäßig mit `WIFI_FAST_SCAN`: Die Suche endet beim ersten passenden WLAN. 2.4.2 setzt vor `WiFi.begin` ausdrücklich `WIFI_ALL_CHANNEL_SCAN` und `WIFI_CONNECT_AP_BY_SIGNAL`. [Espressif beschreibt diese Auswahl und Sortierung](https://docs.espressif.com/projects/esp-idf/en/v4.4/esp32/api-guides/wifi.html#station-basic-configuration). WLAN-Name, Passwort und Router-Konfiguration bleiben unverändert.

`wifi_selection.h` ergänzt eine asynchrone Nachsuche ab 25 Sekunden Laufzeit, nur bei höchstens −70 dBm und höchstens einmal pro Minute. Ein Kandidat muss denselben WLAN-Namen und mindestens WPA2 anbieten, stärker als −70 dBm und mindestens 12 dB besser sein. Nach einem Wechsel gilt eine zweiminütige Pause. Die gewählte BSSID wird nur für die aktuelle Verbindung im RAM festgelegt. Bei ausgefallenem Ziel setzt der bestehende 30-Sekunden-Wiederverbindungsweg die BSSID-Festlegung zurück. Scans haben eine begrenzte Laufzeit; kein wartender Such-/Reconnect-Loop. BSSID und Kanal sind über die lokale Systemdiagnose-API ablesbar.

Die verlängerten HTTP-Fristen aus 2.4.1 sind wieder auf die bisherigen 5 Sekunden für feste Antworten und 1 Sekunde je HTTP-Schreibvorgang begrenzt; das ausdrückliche Schließen unvollständiger Verbindungen bleibt erhalten. Der frühe Seiten-Wächter meldet nach 20 Sekunden einen unvollständigen Programmstart und bietet einen Knopf zum manuellen Neuladen. Kein automatischer Reload-Loop. WLAN-Energiesparmodus wurde nicht verändert; der Status ist nun lesend diagnostizierbar.

Privater Build bestanden; ausschließlich App-Partition geschrieben, Flash-Hash bestätigt. Nach Auswahl des näheren AP wurden etwa −50 statt −80 dBm beobachtet; eine komplette Seite wurde in 0,62 Sekunden geladen. Im Browser wurden echte Govee-Werte und `LIVE · WEBSOCKET` bestätigt. Ein späterer Start zeigte zunächst erneut die schwache Verbindung; deshalb wurde die Nachsuche ergänzt. Beim abschließenden Aufbau wurde Kanal 6 mit etwa −50 dBm statt der zuvor schwachen Verbindung auf Kanal 1 beobachtet. Längerfristiger Betrieb, ein absichtlich herbeigeführter AP-Ausfall und erste Besitzer-Anmeldung bleiben gesonderte Feldtests.

Die Belastungsprüfung mit künstlich nicht lesenden TCP-Clients zeigte außerdem eine bisher nicht begrenzte Schließphase. `SO_SNDTIMEO` wird nun ausdrücklich in Millisekunden gesetzt (HTTP 1 Sekunde, WebSocket 250 ms, Abbruch 250 ms), zusätzlich zur unabhängigen Sendefrist. Das verwendete lwIP berücksichtigt dieses Socket-Limit auch beim Schließen einer vollen Sendewarteschlange; die reine `Stream`-Frist reichte dafür nicht aus. Quellen: [Espressif lwIP: Schließpfad und send_timeout](https://github.com/espressif/esp-lwip/blob/2.1.3-esp/src/api/api_msg.c), lokal geprüftes Arduino-Framework 2.0.17 und WebSockets 2.6.1. Keine Änderung der SDK-/Library-Dateien.

Nach der Schließkorrektur bestand der unveränderte Gerätetest `tests/network_device.py`: unvollständiger HTTP-Header 1,11 Sekunden, unvollständiger WebSocket-Header 0,573 Sekunden; 20 Statusabfragen trotz nicht lesender HTTP-/WebSocket-Clients, schlechteste Antwort 4,835 Sekunden, kein Neustart (Laufzeit 73 bis 113 Sekunden). Danach beide Verlaufsantworten vollständig, 1.606 Raum-Messpunkte, komplette gzip-Seite 43.858 komprimierte / 141.259 entpackte Bytes in 0,87 Sekunden. Maximale beobachtete Schleifenpause 7,812 Sekunden; die gesonderte Erfassung und der SD-Writer blieben aktiv. Das ist ein bestandener begrenzter Lasttest, keine Garantie für unterbrechungsfreien Langzeitbetrieb.

Auch `tests/service_device.py --version 2.4.2` bestand anschließend: normale Daten-/Codier-/Verlaufsantworten vollständig, historischer CSV-Tag 27.11.2026 mit identischem SHA256 wie vor dem ersten Update. Alle 1.554 zuvor gesicherten Raum-Messpunkte erneut mit identischen Zeitstempeln und Werten nachgewiesen; beide gespeicherten Fühlerkorrekturen unverändert. Passwort konfiguriert ohne Speicherfehler, SD bereit, kein weiterer Neustart. Letzter Systemstatus: Startzähler 68, 242 Sekunden Laufzeit, Kanal 13 und −74 dBm. Der zuvor beobachtete starke Kanal-6-Empfang ist daher **kein dauerhafter zugesicherter Zustand**. Die Nachsuche ist implementiert und kompiliert; ein kontrollierter Wechsel-/Ausfalltest mit ausgeschaltetem AP wurde nicht durchgeführt. Keine Router-Einstellungen geändert.
