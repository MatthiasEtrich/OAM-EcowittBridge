# Calculated Climate Values, Illuminance, LDS01 Volume & Statistics

* **Climate pairs (Magnus formula):** For temperature/humidity pairs, **dew point (°C)**, **absolute humidity (g/m³)**, and **VPD (hPa)** can be calculated.
* **Illuminance (Lux):** Calculates illuminance in Lux (`DPST-9-4`) from solar radiation (`W/m²`) using the configurable conversion factor (default `122.0 lx / (W/m²)`).
* **LDS01 Volume (m³):** Optionally calculates tank/cistern volume (`DPST-14-76`) for laser distance sensors (`LDS01 Ch 1–4`) from the measured fill level (`depth_ch`) and the **volume per meter fill level (`m³/m`)** factor.
* **Smoothed value (EMA):** Exponentially moving average over the configured number of samples (`2..100`) to damp short-term fluctuations.
* **Time average:** Time-weighted average over a freely selectable window (`1..1440 min`), optionally updated continuously (*Running*) or sent at the end of each window (*Interval*).
