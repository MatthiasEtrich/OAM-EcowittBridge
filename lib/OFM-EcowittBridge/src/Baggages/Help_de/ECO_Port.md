# Allgemeine Einstellungen & Bus-Lastschutz

* **Anzahl aktiver Ecowitt Gateways (0..4):** Legt fest, wie viele Gateway-Kanäle aktiv sind. Bei `0` bleibt der HTTP-Server komplett deaktiviert.
* **Lokaler HTTP-Server Port:** TCP-Port, auf dem das OpenKNX-Gerät auf HTTP-POST-Pakete der Gateways wartet (Standard: `8080`).
* **Sendeverzögerung nach Neustart (s):** Hält das aktive Senden nach Busspannungsrückkehr für die eingestellte Zeit zurück (`0` = sofort). Eingehende Werte werden währenddessen bereits intern aktualisiert.
* **Max. KNX-Telegramme pro Sekunde:** Begrenzt die Buslast durch eine 2-stufige Sendewarteschlange (`0` = unbegrenzt). Alarme und Schwellwert-Schaltausgänge werden immer mit hoher Priorität vor regulären Messwerten gesendet.
