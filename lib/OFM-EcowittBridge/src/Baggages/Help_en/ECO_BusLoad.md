# Bus Load Protection

* **Startup send delay (s):** Holds back active bus transmission after bus voltage recovery for the configured time (`0` = immediate). Incoming values are already updated internally during this delay.
* **Max. KNX telegrams per second:** Limits bus load using a 2-stage send queue (`0` = unlimited). Alarms and threshold outputs are always sent with high priority ahead of regular measurements.
