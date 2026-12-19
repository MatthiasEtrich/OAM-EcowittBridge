# EcowittBridge (OAM-EcowittBridge / OFM-EcowittBridge)

**EcowittBridge** connects local **Ecowitt weather stations, gateways, and consoles** as well as **Ecowitt sub-GHz IoT actuators** directly to the **KNX bus**—completely without cloud dependency.

---

## Features

### 1. Weather Data Reception (up to 4 Gateways / Consoles)
* **Local HTTP Push Server:** Receives measurement data in the Ecowitt protocol via configurable endpoints (`/gw1` to `/gw4`) directly within your local network.
* **Supported Hardware:** Including GW1100, GW1200, GW2000, GW3000, HP2551/HP2560, WN1900/WN1920/WN1980, WS3800/WS3900/WS3910.
* **Automatic Unit Conversion:** All imperial raw values (°F, inHg, mph, inch) are automatically converted into metric KNX standard values (°C, hPa, m/s, mm, mm/h, m).
* **Calculated Climate Values & Illuminance:**
  * **Magnus Formula:** Dew point (°C), absolute humidity (g/m³), and VPD (hPa) for temperature/humidity sensor pairs.
  * **Illuminance:** Calculates illuminance in Lux (`DPST-9-4`) from solar radiation (`W/m²`).
* **Statistics & Smoothing:** Exponentially moving average (EMA) and time-weighted average (continuously updated or interval-based).
* **Alarms & MDT Threshold Logic:**
  * Min, max, and gradient alarms with hysteresis as well as a per-sensor offline watchdog.
  * Alternatively, **2 independent thresholds** with switch-on/switch-off delay, 1-bit lock object (`DPST-1-1`), and 2-bit forced operation (`DPST-2-1`).
  * Limits, thresholds, gradient thresholds, and time windows can optionally be adjusted dynamically during operation via dedicated KNX communication objects.
* **Battery Monitoring:** Per-sensor battery alarms as well as a gateway group alarm including an optional 14-byte plain text message (`DPST-16-1`, including WS90 goldcap monitoring).
* **Group Presets (Multi-Channel Sensors):** Configurable templates for multi-channel groups (e.g. WH31, WH51/52, WN34, WN35) with targeted per-channel overrides.
* **HTTP Push Forwarding:** Non-blocking forwarding (Core 0) of incoming gateway packets to third-party systems (e.g. Home Assistant, ioBroker, Node-RED).

### 2. IoT Actuator Control (up to 8 Gateways × 16 Devices = 128 Channels)
* **Supported Sub-GHz IoT Devices:**
  * **WFC01:** Smart water timer (On/Off, flow rate in L/min, total water volume in L, water temperature).
  * **WFC02:** Motorized ball valve actuator (On/Off, stepless opening target & feedback `0..100 %`, flow rate, water volume, temperature).
  * **AC1100:** Smart plug with energy metering (On/Off, active power in W, total energy in Wh, voltage in V, current in mA).
* **Autonomous Runtime & Volume Limits:** Supports device-internal shutoff timers (`seconds`) and water volume limits (`liters`) both as fixed ETS defaults and dynamically via KNX preset objects—ensuring reliable shutoff even if the network or KNX bus fails.
* **Alarms & Monitoring:** Gateway offline monitoring, group and per-device battery alarms, as well as min, max, and gradient alarms (including bus presets) on active power or flow rate.

### 3. Bus Load Protection & Hardware
* **Target Hardware:** ESP32 (`REG1_LAN_TP_BASE`) based on the OpenKNX framework.
* **2-Stage KNX Rate Limiter:** Configurable startup delay after reboot and telegram rate limiting per second, prioritizing alarms and switch outputs ahead of regular measurements.

---

## Commissioning

### 1. ETS Configuration
1. Import the application into ETS and configure the number of active weather gateways (`0..4`), HTTP port (default `8080`), startup delay, and telegram rate limit under **EcowittBridge → General settings**.
2. Select the appropriate gateway/console model for each weather gateway and enable the required sensor groups.
3. Optionally enable up to `8` IoT gateways under **IoT Control** (inheriting the IP from weather gateways 1..4 or using a static IP address) and assign paired devices (`WFC01`, `AC1100`, `WFC02`) via their device IDs.

### 2. Ecowitt Gateway Setup (WS View Plus App)
To send weather data to the OpenKNX device:
1. Open the **WS View Plus App**, select your gateway → **Weather Services** → **Customized**.
2. **Protocol Type:** Select `Ecowitt`.
3. **Server IP / Hostname:** Enter the IP address of the OpenKNX device.
4. **Path:** `/gw1` (for Gateway 1, and `/gw2` to `/gw4` accordingly).
5. **Port:** Configured HTTP port (default `8080`).
6. **Upload Interval:** Recommended `16` to `60` seconds.

*(Note: Controlling IoT devices via Slot 85 does not require a customized server push; communication is handled directly via the gateway's local HTTP API.)*

---

### Status LEDs (REG1-LAN-TP-Base)

The three onboard info LEDs indicate the current operating status directly on the device:

| LED | Function | State & Meaning |
| :--- | :--- | :--- |
| **Info LED 1** | Weather Gateways (`0..4`) | **Off:** None active · **Green:** All active online · **Yellow:** Partially offline/fault · **Red:** All offline/fault |
| **Info LED 2** | IoT Gateways (`0..8`) | **Off:** None active · **Green:** All active online · **Yellow:** Partially offline/fault · **Red:** All offline/fault |
| **Info LED 3** | Network Connection | **Green:** Connection established · **Blinking Red:** No network connection |


## Console Diagnostics (USB-Serial / ETS Diagnostics)

The module provides diagnostic and test commands via the OpenKNX console:

| Command | Description |
| :--- | :--- |
| `eco` / `eco status` | Overview of HTTP server, send queues (`High`/`Normal`), and active weather gateways |
| `eco gw <1..4>` | Detailed status, detected IP address, watchdog, and forwarding status of a weather gateway |
| `eco sensors <1..4>` | Current measurements and active bus presets of a weather gateway |
| `eco batt` | List of all detected low batteries and WS90 goldcaps |
| `eco iot` | Status of all active IoT gateways and paired devices |
| `eco iot scan <1..8>` | Queries all IoT devices paired with the gateway including device ID and type |
| `eco iot poll <1..8>` | Triggers an immediate status poll for the specified IoT gateway |
| `eco iot set <gw> <dev> <on\|off>` | Manually switches an IoT device (`gw` 1..8, `dev` 1..16) for functional testing |

---

## Build & Source Code Note

This repository contains all C++ sources, OpenKNX XML configuration files (`EcowittBridge.xml`, `EcowittBridge_*.share.xml`, `EcowittBridge_*.templ.xml`, `EcowittBridge.modules.xml`), mapping headers (`EcowittBridge_Mapping.h`), and ETS help files (`Baggages/Help_de`, `Baggages/Help_en`), allowing both the firmware and `.knxprod` to be built directly without external code generators.
