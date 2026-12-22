# Limit, Gradient, Battery & Offline Alarms

* **Device Monitoring (Battery & Offline Timeout):** Battery status and wireless offline timeout are monitored once per physical sensor or sensor array (including WS90 goldcap and optional gateway group battery alarm with 14-byte plain text message).
* **Min / Max alarm:** Switches to `1` when falling below or exceeding the limit and returns to `0` only after recovering by the configured **hysteresis**. Limits can optionally be adjusted during operation via dedicated bus preset objects.
* **Gradient alarm:** Monitors the rate of change (rise `+` or drop `-`) within the defined time window in minutes. The change threshold and time window can also be adjusted via the bus.
