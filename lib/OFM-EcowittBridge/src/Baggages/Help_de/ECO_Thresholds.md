# 2 Schwellwerte mit Verzögerung, Sperre & Zwangsführung

Im Modus **2 Schwellwerte (MDT-Logik)** stehen zwei unabhängige Schaltausgänge (**SW1** und **SW2**) für Beschattung, Lüftung oder Wind-/Regenschutz bereit:

* **Schwellwert & Hysterese:** Bestimmt Ein- und Rückschaltpunkt. Beide Schwellwerte können optional über eigene Bus-Objekte (`Vorgabe`) dynamisch im Betrieb angepasst werden.
* **Ein- / Ausschaltverzögerung (s):** Der Schwellwert muss ununterbrochen für die eingestellte Zeit über- bzw. unterschritten bleiben, bevor das KO umschaltet.
* **Sperrobjekt (1-Bit, `DPST-1-1`):** `1` sperrt den Schwellwert, `0` gibt ihn wieder frei.
* **Zwangsführung (2-Bit, `DPST-2-1`):** Wert `2` (`10b`) erzwingt **AUS (`0`)**, Wert `3` (`11b`) erzwingt **EIN (`1`)**, `0`/`1` heben die Zwangsführung auf.
