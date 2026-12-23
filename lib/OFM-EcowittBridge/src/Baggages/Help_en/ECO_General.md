# EcowittBridge – Overview, Setup & Diagnostics

This module receives local weather data from up to **4 Ecowitt gateways or consoles** (e.g. GW2000, GW3000, GW1100, GW1200, HP2551, WN1980) via HTTP push within your local network—completely without cloud dependency—and provides all measurements, statistics, and limit/threshold logic on the KNX bus. In addition, up to **8 IoT gateways** with up to **128 sub-GHz actuators** (WFC01, WFC02, AC1100) can be controlled.

## Setup in the Ecowitt App (WS View Plus)
1. Select your gateway -> **Weather Services** -> **Customized**.
2. **Protocol Type:** Select `Ecowitt`.
3. **Server IP / Hostname:** Enter the IP address of the OpenKNX device.
4. **Path:** `/gw1` (for Gateway 1, and `/gw2` to `/gw4` accordingly).
5. **Port:** Configured HTTP port (default: `8080`).
6. **Upload Interval:** Recommended `16` to `60` seconds.
* **Note for multiple gateways:** Each gateway must send to its own dedicated path (`/gw1` through `/gw4`). On first reception, the endpoint binds to the gateway's `PASSKEY` in RAM and rejects conflicting gateways with **HTTP 409** (the weather LED blinks red for at least 60 s; rebooting resets the binding).


## Console Diagnostics (ETS Diagnostics / USB-Serial)
* `eco` / `eco status`: Server status, queue levels (`High`/`Normal`), and gateway overview
* `eco gw <1..4>`: Details, IP address, watchdog, and forwarding status of a weather gateway
* `eco sensors <1..4>`: Live measurements and active bus presets of a weather gateway
* `eco batt`: Overview of all reported low batteries & WS90 goldcaps
* `eco iot`: Status of all IoT gateways & paired actuators (WFC01 / WFC02 / AC1100)
* `eco iot scan <1..8>`: Reads paired IoT devices including device IDs directly from the gateway
* `eco iot poll <1..8>`: Triggers an immediate status poll for an IoT gateway
* `eco iot set <gw> <dev> <on|off>`: Manually switches an IoT device for testing
