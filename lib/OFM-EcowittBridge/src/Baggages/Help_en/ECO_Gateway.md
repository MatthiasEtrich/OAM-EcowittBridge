# Gateway Settings, Sensor Arrays & Sensor Groups

* **Gateway / console model:** Filters the available sensor groups and channels to match the hardware capabilities of the selected Ecowitt model (e.g. max. 8 soil channels on consoles such as HP2551, WN1980, or WS3910; WH52, WN38, LDS01, and WQT01 only on GW2000/GW3000 or newer consoles).
* **Gateway offline timeout (Watchdog):** Sends a `1` on the watchdog CO if no data packet is received from the gateway within the configured time in seconds (`0` = disabled).
* **HTTP push forwarding (Custom Server):** Forwards every received data packet of this gateway unchanged via HTTP POST to a custom target URL (e.g. Home Assistant, ioBroker, or Node-RED).
* **Fast Polling Wind (HTTP API):** Polls wind speed, wind gust, and wind direction every `2..15 seconds` directly via the local gateway API (`/get_livedata_info`) in addition to the regular push—ideal for time-critical blind and awning protection. Requires at least one received push for automatic IP detection.

## Outdoor Sensor Arrays & Standalone Outdoor Sensors
* Enable your actual hardware under **Outdoor Sensor Arrays** (e.g. `WS90`, `WS80`, `WS85`, `WS69`, `WS68`, `WN64`) or **Standalone Outdoor Sensors** (`WH32`, `WH40`).
* The corresponding measurement groups (e.g. *Piezo Rain*, *Classic Rain*, *Solar & UV*, *Wind*, *Outdoor Temp & Humidity*) are automatically unlocked for configuration.
* **Device Monitoring:** Battery warnings, offline timeouts, and optional **goldcap voltage (V)** for the **WS90** are monitored once directly per physical device.

## Sensor Group Operating Modes
* **Disabled:** The sensor group and its communication objects are hidden.
* **Enabled:** Normal operation – measurements, alarms, and thresholds are transmitted to the KNX bus.
* **Muted (keep COs):** All parameters and linked group addresses are retained, but no telegrams are sent to the KNX bus.
