# Bedienung ab Version 2.3.5

## Nach dem Update

1. Die bisherige lokale ESP-Adresse öffnen. Falls eine alte Ansicht erscheint, einmal Strg+Umschalt+R drücken.
2. Live-Daten und Verlauf sind beim ersten Aufruf geöffnet. Jeder Bereich lässt sich über seine ganze Überschrift aufklappen. Die Ansicht und Kurvenauswahl bleiben in diesem Browser gespeichert.
3. Unter „Verlauf & Vergleich“ einen Zeitraum wählen. Die Auswahl reicht von 15 Minuten bis zum gesamten verfügbaren Verlauf. Die vorherige Jahresansicht ist ebenfalls erhalten.
4. Für genaue Grenzen „Benutzerdefiniert“ wählen, Anfang und Ende mit Uhrzeit eingeben und „Zeitraum anzeigen“ drücken. Eingaben gelten für Berlin. Eine nicht vorhandene Uhrzeit beim Frühlingswechsel wird abgelehnt; bei der doppelten Herbststunde das frühere oder spätere Vorkommen wählen. „Zur Live-Ansicht“ beendet den festen Ausschnitt.
5. Unter „Kurven auswählen“ die gewünschten Kategorien öffnen. Die Anzahl ausgewählter Kurven steht jeweils daneben. Temperaturen zeigen Mittelwerte; dünne Min/Max-Spannen bewahren Spitzen. Ein-/Aus-Wechsel bleiben erhalten. Der Hover nennt die verwendeten Messzeiten und Mittelungsfenster. Keine fehlenden Werte werden erfunden.

„Einzelnen SD-Tag anzeigen (UTC)“ und CSV-Export verwenden weiterhin ausdrücklich UTC-Kalendertage. Ein Berliner Tag kann Teile zweier solcher Dateien umfassen. Das Diagramm lädt die benötigten Abschnitte automatisch. Jahresansichten verwenden Berliner Tagesmittel vorhandener Messungen, keine zufällige Tagesstichprobe. Mittelwerte sind messpunktgewichtet und keine Garantie eines vollständig beobachteten Tages. Ein freier Maus-/Touch-Zoom ist noch nicht eingebaut; die genaue Zeitraumeingabe ersetzt ihn vorerst.

## Codierungsebene 2

Der Bereich zeigt das erkannte Lesekatalogprofil. Ohne bestätigte Geräteantwort ist die Liste ausdrücklich ein unbestätigter Katalog. Erfolgreich erkannte Profile blenden darin nicht enthaltene Adressen aus. Kommunikationsfehler entfernen erwartete Datenpunkte nicht.

Die Suche findet Codes, Adressen und Funktionen; Kategorien und „Nur Werkabweichungen“ schränken die Liste weiter ein. Abweichungen sind keine Fehlermeldung. Adresse anklicken, um Optionen, Rohwertbereiche, Einheiten, Abhängigkeiten und Quellen zu öffnen. Die Dokumentation wird erst dann benötigt und getrennt vom Dashboard geladen.

Werkangaben stammen aus der KW2-Serviceanleitung von 2002 und können bei anderen Kessel-/Gerätevarianten abweichen. Nicht eindeutige Angaben bleiben unbekannt. Bedingte Vitocrossal-Werkwerte werden nicht als allgemeiner Vergleichsmaßstab verwendet. „Referenz“ ist der frühere manuell dokumentierte Stand, „Gelesen“ ist ein echter Gerätewert oder ein ausdrücklich ausgewählter SD-Stand. Gespeicherte Codierstände bleiben über das Auswahlfeld aufrufbar und exportierbar.

Die gedruckte B5-Beschreibung enthält überlappende Schaltbedingungen. Diese Unsicherheit ist dokumentiert und wird nicht als sicher geprüfte Regelstrategie ausgegeben. Neuere Codierungen ohne passende Quelle besitzen keine erfundenen Optionen.

## Steuerungs- und Expertenvorschau

Beide Bereiche sind ausschließlich Simulation. Es gibt keine aktivierbare Übertragung an die Heizung. Im normalen Bereich lassen sich sieben Sollwert-/Kennlinienentwürfe vorbereiten, im Expertenbereich nur ein Entwurf für Codierung 73. Eingabemodi sind nach jedem Neuladen aus. Entwürfe bleiben getrennt von aktuellen Werten im Browser erhalten und lassen sich verwerfen.

Für eine serverseitige Simulationsprüfung wird der Wartungsschlüssel aus dem USB-Monitor benötigt. Er erscheint beim Start als „Wartungsschluessel“. Er wird nicht im Browser gespeichert. Erfolgreiche Prüfungen erscheinen im SD-Protokoll ausdrücklich als `control_sim`, niemals als tatsächlich übertragene Einstellungsänderung. Der Expertenentwurf benötigt eine weitere Bestätigung. Die vollständige Adressen-/Schreibsperrliste und Quellen stehen in [Schreibzugriff](SCHREIBZUGRIFF.md).

Reale Änderungen benötigen später eine eigene Entwicklung und ausdrücklich freigegebene Hardwaretests mit Vorher-Sicherung und Rückleseverifikation. Es reicht nicht, einen Schalter in den Einstellungen umzulegen.

## Wartung und Formatierung

Die Formatierung steht ausschließlich im letzten, standardmäßig geschlossenen Wartungsbereich. Nötig sind der lokale Wartungsschlüssel, die Eingabe FORMATIEREN und anschließend zwei Bestätigungen der eingelegten Karte. Sie löscht sämtliche Daten auf dieser Karte. Für das Update und sämtliche Entwicklungstests wurde diese Funktion nicht ausgeführt. Speicherinformationen und Export bleiben im bisherigen Bereich.

## Grenzen der bisherigen Prüfung

Die Software wurde kompiliert, mit nativen C++- und JavaScript-Prüfungen getestet und auf den angeschlossenen ESP übertragen. Quellen, Browseransicht, Entwurfszustand und Sicherheitsantworten wurden separat geprüft. Der ESP am PC empfängt aktuell keine KW-Antworten; die reale Geräteidentifikation, alle Codierabfragen an der Heizung, Montageeinflüsse der Fühler und ein mehrtägiger Betrieb müssen am Aufstellort geprüft werden. Vorhandene individuelle Fühler-Offsets wurden nicht verändert.

Die Datenerfassung läuft in eigenen Aufgaben und benötigt keinen geöffneten Browser. Bei schwacher Verbindung kann ein Diagrammabruf unvollständig bleiben; die Seite kennzeichnet dies und versucht es erneut. Ein vollständiger Jahresdatensatz lag bei der Entwicklung nicht vor. Die Verdichtung und Zeitumstellung wurden mit Software-Testdaten geprüft.

Beim abschließenden Stautest gab es keinen Neustart, aber einzelne Statusantworten bis rund fünf Sekunden. Die korrigierte unvollständige HTTP-Kopfzeile war nach rund einer Sekunde abgefangen. Das ist ein Prüfplatznachweis, keine Zusicherung dauerhaft verzögerungsfreier Erreichbarkeit. Die mobile Sichtprüfung wurde vom Browser-Zugriffsschutz beendet, weil die aktuelle Adresse nicht zuverlässig erkennbar war; sie und die Sichtprüfung des Expertenbereichs sind noch offen.
