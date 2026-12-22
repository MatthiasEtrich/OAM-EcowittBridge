# Berechnete Klimawerte, Helligkeit, LDS01-Volumen & Statistik

* **Klima-Paare (Magnus-Formel):** Für Temperatur-/Luftfeuchte-Paare können **Taupunkt (°C)**, **Absolute Feuchte (g/m³)** und **VPD (hPa)** berechnet werden.
* **Helligkeit (Lux):** Berechnet aus der Solarstrahlung (`W/m²`) die Beleuchtungsstärke in Lux (`DPST-9-4`) über den einstellbaren Umrechnungsfaktor (Standard `122.0 lx / (W/m²)`).
* **LDS01-Volumen (m³):** Berechnet für die Laser-Distanzsensoren (`LDS01 K1–4`) optional das Tank-/Zisternenvolumen (`DPST-14-76`) aus der gemessenen Füllhöhe (`depth_ch`) und dem Faktor **Volumen pro Meter Füllhöhe (`m³/m`)**.
* **Geglätteter Wert (EMA):** Exponentiell gleitender Mittelwert über die eingestellte Anzahl an Messwerten (`2..100`) zur Dämpfung kurzfristiger Schwankungen.
* **Zeit-Durchschnitt:** Zeitgewichteter Mittelwert über ein frei wählbares Zeitfenster (`1..1440 Min.`), wahlweise laufend aktualisiert (*Laufend*) oder am Ende jedes Zeitfensters gesendet (*Intervall*).
