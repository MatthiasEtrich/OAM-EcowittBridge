# Group Presets as Templates & Targeted Overrides (Multi-Channel Sensors)

For multi-channel sensors (e.g. WH31 Ch 1–8, Soil Ch 1–16, WN34/35), the **group preset** serves as a central template for all channels in a group—combined with the option to define targeted exceptions (overrides) for individual sensors:

## 1. Create a Group Preset on the Group Page
* Enable **Show / edit group preset** on the group page to expand the template.
* The group preset starts with a **minimalist default** (all COs and logic disabled), so you only need to enable the desired functions.
* After setup, the group preset can be collapsed again on the group page without losing the configured values.

## 2. Apply & Customize the Group Preset on Individual Sensors
* Select **Apply group preset = Enabled** as the top option directly on the sensor.
* The sensor immediately adopts all settings from the group preset and displays only the communication objects enabled there.
* Using the 4 checkboxes below (**Override: Sending behavior & cycle**, **Alarms / thresholds**, **Smoothing / average**, **Battery monitoring**), you can selectively override individual sections for this sensor while all remaining sections stay linked to the group preset.
* **No data loss:** Your previously configured individual values remain stored in the background and are immediately restored if you switch back to *Individual configuration*.
