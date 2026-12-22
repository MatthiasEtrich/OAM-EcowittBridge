# Ecowitt IoT – Control for WFC01, WFC02 & AC1100

Controls up to **16 sub-GHz IoT devices** per gateway across up to **8 Ecowitt gateways/consoles** (maximum 128 actuators/valves) via the local HTTP API:

* **WFC01 (Water timer):** On/Off switching, autonomous runtime limit (`s`) or water volume limit (`L`) directly on the device, flow rate (`L/min`), total water volume (`L`), and water temperature.
* **WFC02 (Ball valve actuator):** Same as WFC01, plus stepless opening target and feedback (`0..100 %`).
* **AC1100 (Smart plug):** On/Off switching, optional automatic shutoff timer (`s`), active power (`W`), total energy (`Wh`), voltage (`V`), and current (`mA`).
* **Bus preset & remaining time/volume:** Use the combined dropdown to show bus preset and remaining COs and choose whether incoming presets are only stored or start the device immediately.

## Gateway IP Source
* **Inherit IP from Weather Bridge (GW 1..4):** Automatically uses the gateway IP address detected by the weather module—no IP entry required in ETS.
* **Static IP address (GW 1..8):** For additional gateways/consoles (e.g. GW1200, WN1980, WS3910) or fixed IP assignments.
