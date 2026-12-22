# Grenzwert-, Gradienten-, Batterie- & Ausfall-Alarme

* **Geräte-Überwachung (Batterie & Ausfall-Timeout):** Batterie-Status und Funk-Ausfall-Timeout werden einmalig pro physischem Sensor bzw. Sensor-Array überwacht (inkl. WS90-Goldcap und optionalem Gateway-Sammel-Batteriealarm samt 14-Byte-Klartextmeldung).
* **Min / Max-Alarm:** Schaltet bei Unter- oder Überschreitung des Grenzwerts auf `1` und kehrt erst nach Erholung um die eingestellte **Hysterese** auf `0` zurück. Die Grenzwerte sind optional im laufenden Betrieb über eigene Bus-Vorgabe-KOs anpassbar.
* **Gradienten-Alarm:** Überwacht die Änderungsgeschwindigkeit (Anstieg `+` oder Abfall `-`) innerhalb des definierten Zeitfensters in Minuten. Änderungsschwelle und Zeitfenster sind ebenfalls optional über den Bus anpassbar.
