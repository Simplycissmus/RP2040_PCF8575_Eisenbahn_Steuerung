# Das Stellwerk für die Modellbahn meines Vaters

[**Simulator starten**](https://simplycissmus.github.io/model-railway-controller/?lang=de#simulator) · [V2.3 in Betrieb](https://simplycissmus.github.io/model-railway-controller/?lang=de#hardware) · [V2.4 RC1 · ungebaut](https://simplycissmus.github.io/model-railway-controller/?lang=de#study) · [English](README.md)

Die Schalter am Stellpult meines Vaters klicken so schön. Die durften bleiben.

Mit einem Raspberry Pi Pico habe ich ausprobiert, ob ein Knopfdruck für eine ganze Fahrstrasse reicht. Das klappte. Dann musste ich die vielen Kabel unter dem Pult irgendwie bändigen. Dafür habe ich eine schmale Trägerplatine in KiCad entworfen und bei JLCPCB fertigen lassen. Heute läuft die Anlage mit dem **CarrierBoard V2.3 und einem ESP32-S3**.

[![KiCad-Ansicht der 190 × 40 mm grossen Platine](webapp/carrier-v23.png)](https://simplycissmus.github.io/model-railway-controller/?lang=de#hardware)

**Sieben Weichen · Elf Haltepunkte · Sechs Betriebsarten · Drei PCF8575**

> [!WARNING]
> Das Layout dient als Referenz. Der alte Schaltplan weicht davon ab. Die Teileliste beschreibt die Footprints im Layout. Die [Prüfung der Revision](hardware/REVIEW.md) erklärt die offenen Punkte. Es gibt kein freigegebenes Fertigungspaket.

## Was ich heute anders machen würde

Ich würde erst einmal ein Stück weglassen. In der **ungebauten V2.4 RC1** liegt die Antenne über einem Ausschnitt. Alle 76 Kabelkontakte bleiben an ihrem Platz. Die neue Firmware wartet nach einem Neustart auf den ersten Tastendruck. [Vorder- und Rückseite ansehen](https://simplycissmus.github.io/model-railway-controller/?lang=de#study) · [KiCad-Entwurf und offene Punkte](hardware/v2.4/)

**Du möchtest das Stellwerk nachbauen?** Die [Bauteilauswahl und der Prüfplan](hardware/v2.4/BUILD.md) sowie der [Kabelplan](hardware/v2.4/WIRING.md) zeigen, was vor dem ersten Aufbau noch zu klären ist. Das [separate Prüfprogramm](bench/v24/) fragt drei I²C-Adressen ab, ohne die Weichenlogik zu starten. Die externen Treiber und die Verkabelung der Anlage sind separat auszulegen.

## Wer hat das Licht auf Rot gestellt?

<img src="webapp/desk.jpg" alt="Das echte Stellpult mit Gleisplan, Tastern und Schaltern" width="640">

1. Im [Simulator](https://simplycissmus.github.io/model-railway-controller/?lang=de#simulator) einschalten und **D2** wählen.
2. Bei Haltepunkt **3** die Taste **A** drücken. Die grüne Lampe leuchtet.
3. **D4** wählen. W2, W6 und W7 wechseln die Richtung. Haltepunkt 3 zeigt wieder Rot.

Beim [Pico-Versuch](legacy/pico/README.de.md) blieb die Lampe grün. Der S3 lädt für D1 bis D4 jedes Mal das Haltemuster D. Die Tabellen im Simulator entstehen direkt aus der C++-Steuerung. Die Anzeige zeigt Befehle. Die Weichen melden ihre tatsächliche Position nicht zurück. Der Browser nimmt keine Verbindung zur Anlage auf.

## Der Weg von Taste A3

J4, Pad 15 → U1, P02 an 0x20 → ESP32-S3 → U4, P02 an 0x22 → J5, Pad 9 → grüne Lampe. U2 an 0x21 liest die B-Taster. Die [Platinenansicht](https://simplycissmus.github.io/model-railway-controller/?lang=de#hardware) zeigt die Padnummern. Die Orientierung des Gegensteckers am Kabel ist separat zu prüfen.

## Selber ausprobieren

Die [Befehle zum Bauen und Testen](README.md#run-it-locally) laufen im Projektverzeichnis. Der neue Standard `carrier24` ist für das ungebaute [V2.4-Layout](hardware/v2.4/ENGINEERING.md) mit 16 MB Flash und 2 MB Quad-PSRAM gedacht. Die Anwendung wartet auf einen neuen Tastendruck. Das Diagnoseprogramm unter `bench/v24` meldet die Speichergrössen und prüft nur die I²C-Adressen. Die Anlage meines Vaters läuft weiter mit V2.3.

**Achtung beim Nachbau.** Das ältere Ziel `esp32s3` für V2.3 fordert beim Start automatisch C an und kann alle sieben Weichen ansteuern. V2.4 ist ungebaut. Nur eine strombegrenzte 5-V-Schutzkleinspannungsquelle nutzen und ausschliesslich stromlos verbinden. J2 bleibt ohne Buchse. Lasten beim Test getrennt lassen. Die Ausgänge brauchen externe Treiber mit eigener Verriegelung und Zeitbegrenzung.

[MIT-Lizenz](LICENSE) · [Bibliotheken](hardware/v2.4/NOTICE.md)
