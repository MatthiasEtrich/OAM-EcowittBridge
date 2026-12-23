## **Applikationsbeschreibung EcowittBridge**

# EcowittBridge (OAM-EcowittBridge / OFM-EcowittBridge)

Die **EcowittBridge** verbindet lokale **Ecowitt Wetterstationen, Gateways und Konsolen** sowie **Ecowitt Sub-GHz-IoT-Aktoren** direkt und komplett ohne Cloud-Abhängigkeit mit dem **KNX-Bus**.

---

## Funktionsumfang

### 1. Wetterdaten-Empfang (bis zu 4 Gateways / Konsolen)
* **Lokaler HTTP-Push-Server:** Empfängt Messdaten im Ecowitt-Protokoll über konfigurierbare Endpunkte (`/gw1` bis `/gw4`) direkt im lokalen Netzwerk. Die Endpunkte werden automatisch dem sendenden Gateway/Konsole über deren PASSKEY zugeordnet.
* **Unterstützte Hardware:** u. a. GW1100, GW1200, GW2000, GW3000, HP2551/HP2560, WN1900/WN1920/WN1980, WS3800/WS3900/WS3910.
* **Automatische Umrechnung:** Alle imperialen Rohwerte (°F, inHg, mph, inch) werden automatisch in metrische KNX-Standardwerte (°C, hPa, m/s, mm, mm/h, m) umgerechnet.
* **Berechnete Klimawerte & Helligkeit:**
  * **Magnus-Formel:** Taupunkt (°C), Absolute Feuchte (g/m³) und VPD (hPa) für Temperatur-/Luftfeuchte-Paare.
  * **Helligkeit:** Berechnung der Beleuchtungsstärke in Lux (`DPST-9-4`) aus der Solarstrahlung (`W/m²`).
* **Statistik & Glättung:** Exponentiell gleitender Mittelwert (EMA) und zeitgewichteter Durchschnitt (laufend oder intervallbasiert).
* **Alarme & MDT-Schwellwertlogik:**
  * Min-, Max- und Gradienten-Alarme mit Hysterese sowie Sensor-Ausfall-Watchdog.
  * Alternativ **2 unabhängige Schwellwerte** mit Ein-/Ausschaltverzögerung, 1-Bit-Sperrobjekt (`DPST-1-1`) und 2-Bit-Zwangsführung (`DPST-2-1`).
  * Grenzwerte, Schwellwerte, Gradienten-Schwellen und Zeitfenster sind optional über eigene Kommunikationsobjekte im Betrieb vom KNX-Bus aus anpassbar.
* **Batterie-Überwachung:** Einzel-Batteriealarme pro Sensor sowie Gateway-Sammelalarm inkl. optionaler 14-Byte-Klartextmeldung (`DPST-16-1`, inklusive WS90-Goldcap-Überwachung).
* **Sammel-Profile (Mehrkanal-Sensoren):** Konfigurierbare Vorlagen für Mehrkanalgruppen (z. B. WH31, WH51/52, WN34, WN35) mit gezielten Abweichungsmöglichkeiten (Overrides) pro Einzelkanal.
* **HTTP-Push-Weiterleitung:** Nicht-blockierende Weiterleitung (Core 0) eingehender Gateway-Pakete an Drittsysteme (z. B. Home Assistant, ioBroker, Node-RED).

### 2. IoT-Aktorsteuerung (bis zu 8 Gateways × 16 Geräte = 128 Kanäle)
* **Unterstützte Sub-GHz-IoT-Geräte:**
  * **WFC01:** Bewässerungs-Wasser-Timer (Ein/Aus, Durchflussrate in L/min, Gesamtwassermenge in L, Wassertemperatur).
  * **WFC02:** Motor-Kugelventil-Aktuator (Ein/Aus, stufenlose Öffnungsgrad-Vorgabe & -Rückmeldung `0..100 %`, Durchfluss, Wassermenge, Temperatur).
  * **AC1100:** Schaltsteckdose mit Energiemessung (Ein/Aus, Wirkleistung in W, Gesamtenergie in Wh, Spannung in V, Stromstärke in mA).
* **Autarke Laufzeit- & Mengenbegrenzung:** Unterstützung der geräteinternen Abschalt-Timer (`Sekunden`) und Wassermengen-Limits (`Liter`) sowohl als fester ETS-Standardwert als auch dynamisch über KNX-Vorgabeobjekte – für sicheres Abschalten selbst bei Netzwerk- oder Busausfall.
* **Alarme & Überwachung:** Gateway-Offline-Überwachung, Sammel- und Einzel-Batteriealarm sowie Min-, Max- und Gradienten-Alarme (inkl. Bus-Vorgaben) auf Wirkleistung bzw. Durchflussrate.

### 3. Bus-Lastschutz & Hardware
* **Ziel-Hardware:** ESP32 (`REG1_LAN_TP_BASE`) auf Basis des OpenKNX-Frameworks.
* **2-stufiger KNX-Rate-Limiter:** Einstellbare Startverzögerung nach Neustart sowie Begrenzung der Telegrammrate pro Sekunde mit Priorisierung von Alarmen und Schaltausgängen vor regulären Messwerten.

---

## Inbetriebnahme

### 1. Einrichtung in der ETS
1. Applikation in die ETS importieren und unter **EcowittBridge → Allgemeine Einstellungen** die gewünschte Anzahl aktiver Wetter-Gateways (`0..4`), den HTTP-Port (Standard `8080`), die Startverzögerung sowie das Telegramm-Rate-Limit festlegen.
2. Pro Wetter-Gateway das passende Konsolen-/Gateway-Modell wählen und die benötigten Sensorgruppen aktivieren.
3. Optional unter **IoT-Steuerung** bis zu `8` IoT-Gateways aktivieren (IP-Übernahme von Wetter-Gateway 1..4 oder statische IP-Adresse) und die angelernten Geräte (`WFC01`, `AC1100`, `WFC02`) über ihre Device-ID zuweisen.

### 2. Einrichtung der Ecowitt-Gateways (WS View Plus App)
Für die Übertragung der Wetterdaten an das OpenKNX-Gerät:
1. In der **WS View Plus App** das Gateway auswählen → **Weather Services** → **Customized** öffnen.
2. **Protocol Type:** `Ecowitt` wählen.
3. **Server IP / Hostname:** IP-Adresse des OpenKNX-Geräts eintragen.
4. **Path:** `/gw1` (für Gateway 1, entsprechend `/gw2` bis `/gw4`).
5. **Port:** Konfigurierter HTTP-Port (Standard `8080`).
6. **Upload Interval:** Empfohlen `16` bis `60` Sekunden.

*(Hinweis: Für die Steuerung von IoT-Geräten über Slot 85 ist kein Custom-Server-Push erforderlich; die Kommunikation erfolgt direkt über die lokale HTTP-API des Gateways.)*

---

### Status-LEDs (REG1-LAN-TP-Base)

Die drei Info-LEDs der Hardware signalisieren direkt am Gerät den aktuellen Betriebszustand:

| LED | Funktion | Zustand & Bedeutung |
| :--- | :--- | :--- |
| **Info-LED 3** | Wetter-Gateways (`0..4`) | **Aus:** Keine aktiv · **Grün:** Alle aktiv online · **Gelb:** Teilweise gestört/offline · **Rot:** Alle gestört/offline, **Grün blinkend:** mehrer Gateways auf einem Einsprungpunkt (/gw1 .. /gw4) |
| **Info-LED 2** | IoT-Gateways (`0..8`) | **Aus:** Keine aktiv · **Grün:** Alle aktiv online · **Gelb:** Teilweise gestört/offline · **Rot:** Alle gestört/offline |
| **Info-LED 1** | Netzwerk-Verbindung | **Grün:** Verbindung hergestellt · **Rot:** Keine Netzwerkverbindung |

**Button 3:** Ein langer Tastendruck löscht alle PASSKEY-Zuordnungen.


## Konsolen-Diagnose (USB-Serial / ETS-Diagnose)

Das Modul stellt umfangreiche Diagnose- und Testbefehle über die OpenKNX-Konsole bereit:

| Befehl | Beschreibung |
| :--- | :--- |
| `eco` / `eco status` | Übersicht über HTTP-Server, Sendewarteschlangen (`High`/`Normal`) und aktive Wetter-Gateways mit PASSKEY |
| `eco gw <1..4>` | Detailstatus, erkannte IP-Adresse, Watchdog und Forwarding-Status eines Wetter-Gateways |
| `eco sensors <1..4>` | Aktuelle Messwerte und aktive Bus-Vorgaben eines Wetter-Gateways |
| `eco batt` | Liste aller erkannten schwachen Batterien und WS90-Goldcaps |
| `eco iot` | Status aller aktiven IoT-Gateways und angelernten Geräte |
| `eco iot scan <1..8>` | Liest alle am Gateway gekoppelten IoT-Geräte inklusive Device-ID und Typ aus |
| `eco iot poll <1..8>` | Löst eine sofortige Statusabfrage für das angegebene IoT-Gateway aus |
| `eco iot set <gw> <dev> <on\|off>` | Schaltet ein IoT-Gerät (`gw` 1..8, `dev` 1..16) manuell zum Funktionstest |

---

## Hinweis zum Build & Quellcode

Dieses Repository enthält sämtliche C++-Quellen, die OpenKNX-XML-Konfigurationsdateien (`EcowittBridge.xml`, `EcowittBridge_*.share.xml`, `EcowittBridge_*.templ.xml`, `EcowittBridge.modules.xml`), die Mapping-Header (`EcowittBridge_Mapping.h`) sowie die ETS-Hilfetexte (`Baggages/Help_de`), sodass Firmware und `.knxprod` direkt ohne zusätzliche Code-Generatoren gebaut werden können.
