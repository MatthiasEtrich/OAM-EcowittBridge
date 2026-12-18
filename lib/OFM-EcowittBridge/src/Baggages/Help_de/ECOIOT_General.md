# Ecowitt IoT – Steuerung für WFC01, WFC02 & AC1100

Steuert über die lokale HTTP-API von bis zu **8 Ecowitt Gateways/Konsolen** jeweils bis zu **16 Sub-GHz-IoT-Geräte** (maximal 128 Aktoren/Ventile):

* **WFC01 (Wasser-Timer):** Schalten Ein/Aus, Zeitbegrenzung (s) oder Mengenbegrenzung (L) direkt auf dem Gerät, Durchflussrate (L/min), Gesamtwassermenge (L) und Wassertemperatur.
* **WFC02 (Kugelventil-Aktuator):** Wie WFC01, zusätzlich stufenlose Öffnungsgrad-Vorgabe und -Rückmeldung (`0..100 %`).
* **AC1100 (Schaltsteckdose):** Schalten Ein/Aus, optionale automatische Abschaltzeit (s), Wirkleistung (W), Gesamtenergie (Wh), Spannung (V) und Strom (mA).

## Gateway-IP-Quelle
* **IP von Wetter-Bridge übernehmen (GW 1..4):** Nutzt automatisch die vom Wettermodul erkannte IP-Adresse des jeweiligen Gateways – keine IP-Eingabe in der ETS nötig.
* **Statische IP-Adresse (GW 1..8):** Für zusätzliche Gateways/Konsolen (z. B. GW1200, WN1980, WS3900) oder feste IP-Vergabe.
