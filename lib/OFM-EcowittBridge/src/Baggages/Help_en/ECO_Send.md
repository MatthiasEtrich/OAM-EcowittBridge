# Measurements & Sending Behavior

All imperial Ecowitt units are automatically converted into metric KNX standard values (°C, hPa, m/s, mm, mm/h, m).

* **Disabled:** The communication object is hidden and no telegrams are sent.
* **Cyclic only:** Sends the current measurement at the configured interval in seconds.
* **On change only:** Sends immediately as soon as the absolute *or* relative change compared to the last transmitted value is reached.
* **Cyclic and on change:** Combines both methods (recommended for temperature, humidity, and wind).
* **Do not send (read request only):** The communication object remains active and responds to read requests (`Read` flag) from the KNX bus with the current value, but never sends telegrams autonomously.
