# Messwerte & Sendeverhalten

Alle imperialen Ecowitt-Einheiten werden automatisch in metrische KNX-Standardwerte umgerechnet (°C, hPa, m/s, mm, mm/h, m).

* **Deaktiviert:** Das Kommunikationsobjekt ist ausgeblendet und es werden keine Telegramme gesendet.
* **Nur zyklisch:** Sendet den aktuellen Messwert fest im eingestellten Sekunden-Intervall.
* **Nur bei Änderung:** Sendet sofort, sobald die absolute *oder* relative Änderung gegenüber dem zuletzt gesendeten Wert erreicht ist.
* **Zyklisch und bei Änderung:** Kombiniert beide Verfahren (empfohlen für Temperaturen, Feuchte und Wind).
* **Nicht senden (nur auf Leseanfrage):** Das Kommunikationsobjekt bleibt aktiv und beantwortet Leseanfragen (`Read-Flag`) vom KNX-Bus mit dem aktuellen Messwert, sendet aber niemals selbstständig Telegramme.
