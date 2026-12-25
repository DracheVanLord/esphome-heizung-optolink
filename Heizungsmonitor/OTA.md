# Firmware über das Heimnetz aktualisieren

## Auf dem bereits eingerichteten PC

1. Im GitHub-Fork unter **Actions → ESP32 Dashboard Firmware** den erfolgreichen Lauf für den gewünschten, geprüften Commit öffnen. Das Artefakt **esp32-dashboard-…** als ZIP herunterladen. Für den Entwurfszweig den Lauf des Pull Requests wählen.
2. **Update-vorbereiten.cmd** im Ordner Heizungsmonitor doppelklicken. ZIP auswählen und die Herkunft bestätigen. Die Datei mit der Endung **.hmota** entsteht neben dem ZIP. Dafür werden Python mit Tk und Node.js 22 oder neuer benötigt.
3. Im vertrauten Heimnetz die ESP-Seite mit Strg + F5 neu laden, anmelden und **Firmware über WLAN aktualisieren** öffnen. Das signierte Paket auswählen und die Installation bestätigen. Keine SD-Wartung oder Exporte gleichzeitig starten.
4. Gerät am Strom und Browser geöffnet lassen. Die neue App muss nach dem Neustart innerhalb von 150 Sekunden erreichbar sein. Bei Erfolg wechselt die angezeigte Partition zwischen app0 und app1. Nach dem Neustart neu anmelden.

Beim WLAN-Update werden nur App und OTA-Startauswahl geschrieben. SD-Daten, WLAN-Profil, Passwort und Kalibrierungen bleiben erhalten. Während des Neustarts entsteht eine kurze Messpause. Bei Verbindungsverlust während der Übertragung kann die Seite die bestätigte Position erneut abfragen. Nach 90 Sekunden ohne Daten verwirft der ESP eine laufende Übertragung. Bei unklarem Ausgang nach dem Neustart erst die aktive Partition und Version kontrollieren.

## Einmalige USB-Einrichtung für einen neuen Monitor

Im privaten Projekt mit lokalem include/wifi_secrets.h den Befehl `node tools/ota_sign.mjs provision include/ota_public.local.h` ausführen und die Firmware mit dem mitgelieferten min_spiffs-Layout per USB installieren. Die Datei enthält ausschließlich den öffentlichen Schlüssel und kennzeichnet das private Installationsimage. WLAN-Profil und öffentlicher Schlüssel werden auf dem Gerät hinterlegt. Ein bestehender öffentlicher Schlüssel wird bei der Einrichtung nicht automatisch ersetzt.

Der private RSA-Schlüssel liegt unter `%LOCALAPPDATA%\ESP32-Starter\OTA\signing-private.pem`. Er ist eine unverschlüsselte lokale Datei. Zugriff auf das Windows-Konto schützen und eine verschlüsselte Sicherung anlegen. Bei Schlüsselverlust ist eine neue, gezielte USB-Provisionierung erforderlich. Keine privaten Installationsimages, Flash-Sicherungen oder Schlüssel veröffentlichen.

## Grenzen

Die lokale Freigabe prüft die SHA-256-Summe aus dem ZIP und eine App-Kennung. Beide kommen aus dem Download. Ausschließlich vertrauenswürdige Builds signieren. Die App prüft die RSA-2048-Signatur des SHA-256-Digests und den Digest der übertragenen Daten, bevor sie die Startpartition umstellt. Ein älteres gültig signiertes Paket ist weiterhin installierbar. Der Schutz gilt für diesen Updateweg. Physischer Flashzugriff bleibt möglich.

HTTP im Heimnetz ist unverschlüsselt, auch bei der Anmeldung. Der Gerätespeicher enthält das WLAN-Profil. Der Anmeldevorgang benötigt Cookies. Eine verlorene Antwort auf die laufende Passwortprüfung wird erneut abgefragt. Bei verlorenem Startaufruf nach etwa 30 Sekunden erneut anmelden. Passwort nur lokal eingeben.

Mit aktiviertem ESP-IDF-Rollback bleibt ein neuer Stand bis zur Prüfung vorläufig. Frühestens nach 20 Sekunden prüft die App WLAN, kürzlichen HTTP-Eingang, gespeichertes Passwort, Provisionierung und Lebenszeichen der beiden Messtasks. Bei ausbleibender Bestätigung fordert sie nach 150 Sekunden die Rückkehr zur vorherigen App an. Die Erreichbarkeit eines bestimmten Sensors ist keine Startbedingung. Bei einem blockierten Gerät, beschädigtem Flash oder fehlender gültiger Vorgängerversion kann eine USB-Reparatur nötig sein.
