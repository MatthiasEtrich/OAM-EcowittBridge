# Wetter-Gateway-Einstellungen, Weiterleitung & Sensorgruppen

* **Gateway- / Konsolen-Modell:** Filtert die verfügbaren Sensor-Gruppen und Kanäle passend zu den Hardware-Fähigkeiten des jeweiligen Ecowitt-Modells (z. B. maximal 8 Bodenkanäle bei Konsolen; WH52, WN38 und LDS01 nur bei GW2000/GW3000).
* **Gateway-Ausfall Timeout (Watchdog):** Sendet eine `1` auf das Watchdog-KO, wenn innerhalb der eingestellten Zeit (in Sekunden) kein Datenpaket vom Gateway eingetroffen ist. `0` deaktiviert den Watchdog.
* **HTTP-Push Weiterleitung (Custom Server):** Leitet jedes empfangene Datenpaket dieses Gateways unverändert per HTTP-POST an eine eigene Ziel-URL weiter (z. B. Home Assistant, ioBroker oder Node-RED).

## Sensorgruppen-Betriebsarten
* **Deaktiviert:** Die Sensor-Gruppe und ihre Kommunikationsobjekte sind ausgeblendet.
* **Aktiviert:** Normalbetrieb – Messwerte, Alarme und Schwellwerte werden auf den KNX-Bus gesendet.
* **Stummgeschaltet (KOs behalten):** Alle Parameter und verknüpften Gruppenadressen bleiben erhalten, es werden jedoch keine Telegramme auf den KNX-Bus gesendet.
