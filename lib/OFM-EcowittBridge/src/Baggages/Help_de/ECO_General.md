# EcowittBridge – Übersicht, Einrichtung & Diagnose

Das Modul empfängt lokale Wetterdaten von bis zu **4 Ecowitt Gateways oder Konsolen** (z. B. GW2000, GW3000, GW1100, GW1200, HP2551, WN1980) per HTTP-Push im eigenen Heimnetzwerk – komplett ohne Cloud-Anbindung – und stellt alle Messwerte, Statistiken sowie Grenzwert-/Schwellwert-Logiken auf dem KNX-Bus bereit.

## Einrichtung in der Ecowitt App (WS View Plus)
1. Gateway auswählen -> **Weather Services** -> **Customized** öffnen.
2. **Protocol Type:** `Ecowitt` auswählen.
3. **Server IP / Hostname:** IP-Adresse des OpenKNX-Geräts eintragen.
4. **Path:** `/gw1` (für Gateway 1, entsprechend `/gw2` bis `/gw4`).
5. **Port:** Konfigurierter HTTP-Port (Standard: `8080`).
6. **Upload Interval:** Empfohlen `16` bis `60` Sekunden.

## Konsolen-Diagnose (ETS-Diagnose / USB-Serial)
* `eco` / `eco status`: Server-Status, Queue-Füllstände (`High`/`Normal`) und Gateway-Übersicht
* `eco gw <1..4>`: Details, IP-Adresse, Watchdog und Forwarding eines Gateways
* `eco sensors <1..4>`: Live-Messwerte und aktive Bus-Vorgaben eines Gateways
* `eco batt`: Übersicht aller gemeldeten schwachen Batterien & WS90-Goldcaps
