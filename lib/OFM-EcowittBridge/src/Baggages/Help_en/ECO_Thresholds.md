# 2 Thresholds with Delay, Lock & Forced Operation

In **2 thresholds with delay (MDT logic)** mode, two independent switch outputs (**TH1** and **TH2**) are available for shading, ventilation, or wind/rain protection:

* **Threshold & hysteresis:** Defines switch-on and switch-off points. Both thresholds can optionally be adjusted dynamically during operation via dedicated bus preset objects.
* **Switch-on / switch-off delay (s):** The threshold must remain exceeded or undershot continuously for the configured time before the CO switches.
* **Lock object (1-bit, `DPST-1-1`):** `1` locks the threshold output, `0` unlocks it.
* **Forced operation (2-bit, `DPST-2-1`):** Value `2` (`10b`) forces **OFF (`0`)**, value `3` (`11b`) forces **ON (`1`)**, `0`/`1` release forced operation.
