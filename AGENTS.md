# Auslieferung des Heizungsmonitors

Für jedes fertiggestellte Update gilt auf ausdrücklichen Wunsch von Micha vom 17.12.2026

- Änderungen auf GitHub sichern und die geprüfte Firmware zusätzlich als normale GitHub-Veröffentlichung mit Versionsnummer und herunterladbaren Dateien bereitstellen.
- Im übergeordneten Projektordner unter `Versionen/<Version>/` die signierte `.hmota`-Datei, den geprüften öffentlichen Build, Versionshinweise und Prüfsummen ablegen. Vorhandene Versionen aufbewahren. Keine WLAN-Zugangsdaten oder privaten Signierschlüssel veröffentlichen.
- Die Abschlussantwort enthält einen anklickbaren absoluten Link zum jeweiligen Versionsordner.
- Micha lädt die Datei selbst über das Dashboard auf den ESP. Keine automatische Installation, kein USB-Flash und keine zusätzliche Bedienung des Browsers zum Installieren, sofern er das nicht für einen konkreten Fall ausdrücklich verlangt.
- Klar angeben, welche Version gebaut und welche tatsächlich auf dem Gerät geprüft wurde.
