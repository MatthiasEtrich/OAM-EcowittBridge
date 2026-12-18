# Grenzwert-, Gradienten-, Batterie- & Störungsalarme

Im Modus **Grenzwert- & Gradienten-Alarme** stehen pro Messwert bis zu 4 eigene 1-Bit-Alarmobjekte (`DPST-1-5`) bereit:

* **Min- / Max-Alarm:** Schaltet auf `1` bei Unter- bzw. Überschreitung des Grenzwerts und erst nach Rückkehr um die eingestellte **Hysterese** wieder auf `0`. Die Grenzwerte können optional über eigene Bus-Objekte (`Vorgabe`) im Betrieb angepasst werden.
* **Gradienten-Alarm:** Überwacht die Änderungsgeschwindigkeit (Anstieg `+` oder Abfall `-`) innerhalb des definierten Zeitfensters in Minuten. Auch die Änderungs-Schwelle ist optional über den Bus anpassbar.
* **Sensor-Ausfall Timeout:** Sendet `1`, falls ein einzelner Funksensor über die eingestellte Zeit in Minuten keine neuen Werte mehr im Gateway-Paket liefert.
* **Batterie-Überwachung:** Überwacht wahlweise pro Sensor (`+8`) und/oder als Gateway-Sammelalarm (inkl. optionaler 14-Byte-Klartextmeldung) die Batteriespannung bzw. den WS90-Goldcap.
