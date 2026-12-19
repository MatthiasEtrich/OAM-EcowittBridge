# Bus-Lastschutz

* **Sendeverzögerung nach Neustart (s):** Hält das aktive Senden nach Busspannungsrückkehr für die eingestellte Zeit zurück (`0` = sofort). Eingehende Werte werden währenddessen bereits intern aktualisiert.
* **Max. KNX-Telegramme pro Sekunde:** Begrenzt die Buslast durch eine 2-stufige Sendewarteschlange (`0` = unbegrenzt). Alarme und Schwellwert-Schaltausgänge werden immer mit hoher Priorität vor regulären Messwerten gesendet.
