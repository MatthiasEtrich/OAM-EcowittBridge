# Ecowitt IoT – Steuerung für WFC01, WFC02 & AC1100

Steuert über die lokale HTTP-API bis zu **16 Sub-GHz-IoT-Geräte** pro Gateway an bis zu **8 Ecowitt Gateways/Konsolen** (maximal 128 Aktoren/Ventile):

* **WFC01 (Wasser-Timer):** Ein-/Ausschalten, autarke Laufzeitbegrenzung (`s`) oder Wassermengenbegrenzung (`L`) direkt im Gerät, Durchflussrate (`L/min`), Gesamtwassermenge (`L`) und Wassertemperatur.
* **WFC02 (Kugelventil-Aktuator):** Wie WFC01, zusätzlich stufenlose Öffnungsgrad-Vorgabe und -Rückmeldung (`0..100 %`).
* **AC1100 (Schaltsteckdose):** Ein-/Ausschalten, optionale automatische Abschaltzeit (`s`), Wirkleistung (`W`), Gesamtenergie (`Wh`), Spannung (`V`) und Stromstärke (`mA`).
* **Bus-Vorgabe & Restzeit/-menge:** Über das kombinierte Auswahlfeld lassen sich Bus-Vorgabe- und Rest-KOs einblenden und wahlweise nur als Vorgabe speichern oder beim Empfang sofort starten.

## IP-Quelle des Gateways
* **IP von Wetter-Bridge übernehmen (GW 1..4):** Nutzt automatisch die vom Wettermodul erkannte IP-Adresse des Gateways – keine IP-Eingabe in der ETS nötig.
* **Statische IP-Adresse (GW 1..8):** Für zusätzliche Gateways/Konsolen (z. B. GW1200, WN1980, WS3910) oder feste IP-Zuweisung.
