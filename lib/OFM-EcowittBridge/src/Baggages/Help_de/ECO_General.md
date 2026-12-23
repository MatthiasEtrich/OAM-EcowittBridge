# EcowittBridge – Übersicht, Einrichtung & Diagnose

Das Modul empfängt lokale Wetterdaten von bis zu **4 Ecowitt Gateways oder Konsolen** (z. B. GW2000, GW3000, GW1100, GW1200, HP2551, WN1980) per HTTP-Push im eigenen Heimnetzwerk – komplett ohne Cloud-Anbindung – und stellt alle Messwerte, Statistiken sowie Grenzwert-/Schwellwert-Logiken auf dem KNX-Bus bereit. Zusätzlich lassen sich bis zu **8 IoT-Gateways** mit insgesamt bis zu **128 Sub-GHz-Aktoren** (WFC01, WFC02, AC1100) steuern.

## Einrichtung in der Ecowitt App (WS View Plus)
1. Gateway auswählen -> **Weather Services** -> **Customized** öffnen.
2. **Protocol Type:** `Ecowitt` auswählen.
3. **Server IP / Hostname:** IP-Adresse des OpenKNX-Geräts eintragen.
4. **Path:** `/gw1` (für Gateway 1, entsprechend `/gw2` bis `/gw4`).
5. **Port:** Konfigurierter HTTP-Port (Standard: `8080`).
6. **Upload Interval:** Empfohlen `16` bis `60` Sekunden.
* **Hinweis bei mehreren Gateways:** Jedes Gateway muss auf seinen eigenen Pfad (`/gw1` bis `/gw4`) senden. Der Endpunkt merkt sich beim ersten Empfang den `PASSKEY` des Gateways im RAM und weist abweichende Gateways mit **HTTP 409** ab (die Wetter-LED blinkt in diesem Fall mindestens 60 s grün; ein Neustart oder langer Tastendruck auf die nebenliegende Taste hebt die Bindung wieder auf).


## Konsolen-Diagnose (ETS-Diagnose / USB-Serial)
* `eco` / `eco status`: Server-Status, Queue-Füllstände (`High`/`Normal`) und Gateway-Übersicht
* `eco gw <1..4>`: Details, IP-Adresse, Watchdog und Forwarding eines Wetter-Gateways
* `eco sensors <1..4>`: Live-Messwerte und aktive Bus-Vorgaben eines Wetter-Gateways
* `eco batt`: Übersicht aller gemeldeten schwachen Batterien & WS90-Goldcaps
* `eco iot`: Status aller IoT-Gateways & angelernten Aktoren (WFC01 / WFC02 / AC1100)
* `eco iot scan <1..8>`: Liest gekoppelte IoT-Geräte samt Device-IDs direkt vom Gateway aus
* `eco iot poll <1..8>`: Löst sofort eine Status-Abfrage für ein IoT-Gateway aus
* `eco iot set <gw> <dev> <on|off>`: Schaltet ein IoT-Gerät manuell zum Testen
