# Gateway-Einstellungen, Sensor-Arrays & Sensorgruppen

* **Gateway- / Konsolen-Modell:** Filtert die verfügbaren Sensorgruppen und Kanäle passend zu den Hardware-Fähigkeiten des gewählten Ecowitt-Modells (z. B. max. 8 Bodenkanäle bei Konsolen wie HP2551, WN1980 oder WS3910; WH52, WN38, LDS01 und WQT01 nur bei GW2000/GW3000 bzw. neueren Konsolen).
* **Gateway-Ausfall Timeout (Watchdog):** Sendet eine `1` auf dem Watchdog-KO, wenn innerhalb der eingestellten Zeit (in Sekunden) kein Datenpaket mehr vom Gateway empfangen wurde (`0` = deaktiviert).
* **HTTP-Push Weiterleitung (Custom Server):** Leitet jedes empfangene Datenpaket dieses Gateways unverändert per HTTP-POST an eine eigene Ziel-URL weiter (z. B. Home Assistant, ioBroker oder Node-RED).
* **Schnell-Polling Wind (HTTP-API):** Fragt Windgeschwindigkeit, Windböen und Windrichtung zusätzlich zum regulären Push alle `2..15 Sekunden` direkt über die lokale Gateway-API (`/get_livedata_info`) ab – ideal für zeitkritischen Raffstore- und Markisenschutz. Voraussetzung ist mindestens ein empfangener Push zur automatischen IP-Erkennung.

## Außen-Sensor-Arrays & Einzel-Außensensoren
* Aktivieren Sie unter **Außen-Sensor-Arrays** (z. B. `WS90`, `WS80`, `WS85`, `WS69`, `WS68`, `WN64`) bzw. **Einzel-Außensensoren** (`WH32`, `WH40`) die tatsächlich vorhandene Hardware.
* Die zugehörigen Messwert-Gruppen (z. B. *Regen Piezo*, *Regen Klassisch*, *Solar u. UV*, *Wind*, *Außentemp u. -feuchte*) werden daraufhin automatisch zur Aktivierung freigeschaltet.
* **Geräte-Überwachung:** Batterie-Warnung, Ausfall-Timeout sowie beim **WS90** optional die **Goldcap-Spannung (V)** werden einmalig direkt am physischen Gerät überwacht.

## Betriebsarten der Sensorgruppen
* **Deaktiviert:** Die Sensorgruppe und ihre Kommunikationsobjekte sind ausgeblendet.
* **Aktiviert:** Normalbetrieb – Messwerte, Alarme und Schwellwerte werden auf den KNX-Bus gesendet.
* **Stummgeschaltet (KOs behalten):** Alle Parameter und verknüpften Gruppenadressen bleiben erhalten, es werden jedoch keine Telegramme auf den KNX-Bus gesendet.
