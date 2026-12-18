# Berechnete Klimawerte, Helligkeit & Statistik

* **Klimapaare (Magnus-Formel):** Für Temperatur-/Luftfeuchte-Paare können **Taupunkt (°C)**, **Absolute Feuchte (g/m³)** und **VPD (hPa)** berechnet werden.
* **Helligkeit (Lux):** Berechnet aus der Solarstrahlung (`W/m²`) über den einstellbaren Umrechnungsfaktor (Standard `122.0 lx / (W/m²)`) die Beleuchtungsstärke in Lux (`DPST-9-4`).
* **Geglätteter Wert (EMA):** Exponentiell gleitender Mittelwert über die eingestellte Anzahl an Messwerten (`2..100`) zur Dämpfung kurzfristiger Schwankungen.
* **Zeit-Durchschnitt:** Zeitgewichteter Mittelwert über ein frei wählbares Fenster (`1..1440 Min`), wahlweise stetig aktualisiert (*Laufend*) oder exakt am Fensterende gesendet (*Intervall*).
