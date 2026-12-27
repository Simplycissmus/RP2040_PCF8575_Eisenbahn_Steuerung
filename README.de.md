# Ein Stellwerk für die Modellbahn meines Vaters

[English](README.md) · **Deutsch**

Mein Vater hat die Anlage mit Relais und Schaltern aufgebaut. Die Schalter machen beim Umlegen ein sattes Klick. Die wollte er behalten. Unter dem Stellpult hat sich dafür einiges getan.

Angefangen haben wir mit einem **Raspberry Pi Pico**. Heute läuft die Anlage meines Vaters mit unserem **CarrierBoard V2.3**. Wir haben die 190 × 40 mm grosse Platine in KiCad entworfen und fertigen und bestücken lassen. In der Mitte sitzt ein **ESP32-S3**, links davon drei PCF8575 für die Ein- und Ausgänge.

[![KiCad-Ansicht unseres CarrierBoard V2.3 mit Anschlüssen links und USB-C rechts](webapp/carrier-v23.png)](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/?lang=de#hardware)

**[Platine erkunden](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/?lang=de#hardware)** · [Pico-Simulator ausprobieren](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/?lang=de#simulator) · [Pico-Firmware](src/)

## Was passiert, wenn mein Vater auf A3 drückt?

Vom Stellpult kommt der Tastendruck an J4 an. Der erste Port-Expander U1 liest den Taster. Über I²C erfährt der ESP32-S3 davon und steuert über U4 und den Stecker J5 die grüne Anzeige für Haltepunkt 3 an. Die Weichensignale für W1 bis W7 verlassen die Platine über J6.

## Zwei Generationen, eine kleine Überraschung

Schalte in D2 den Haltepunkt 3 mit der A-Taste auf Grün und wähle D4. Was sollte mit dem Licht passieren?

| Stand | Haltepunkt 3 nach dem Wechsel |
|---|---|
| Pico und der hier veröffentlichte Simulator | Bleibt grün. Die Fahrstrasse übernimmt die manuelle Einstellung. |
| Firmware für das CarrierBoard V2.3 | Wechselt auf Halt. Die Fahrstrasse lädt die Vorgaben von D neu. |

Hier findest du den Quellcode der Pico-Generation und die Beschreibung der späteren Platine. Die ESP32-S3-Firmware und die Fertigungsunterlagen sind nicht Teil dieses Repositories.

![Stellwerk mit Fahrstrasse D4 und manuell freigegebenem Haltepunkt 3](docs/stellwerk.png)

## Den Pico-Simulator ausprobieren

1. **Einschalten** bringt das Stellwerk in die Grundstellung C. Nur W6 steht auf Abzweig.
2. **D2** stellt die erste Fahrstrasse für diesen Vergleich. Schau auf W2, W6 und W7.
3. **D4** schaltet genau diese drei Weichen um. Die anderen vier bleiben stehen.

Für einen zweiten Versuch gib Haltepunkt 3 mit der A-Taste frei. Wechsle zwischen D1 und D4. Der Haltepunkt bleibt grün, bis du ihn mit B auf Halt stellst oder mit C oder D die entsprechende Grundbelegung lädst. Die Taste D heisst im Code `T_OP`.

Der Simulator zeigt die angeforderten Stellungen. Eine klemmende Weiche oder einen Zug auf dem Gleis könnte er nicht erkennen. Auch die separate Konsole lässt sich im Browser ausprobieren. Sie liefert dem RP2040 keine Rückmeldung.

## Pico-Version · Von der Taste zum Relais

Der [StateManager](src/StateManager.cpp) wählt die Betriebsart. Die [Weichensteuerung](src/Weichensteuerung.cpp) setzt die Fahrstrasse mit Relaisimpulsen. Die [Haltepunktsteuerung](src/Haltepunktsteuerung.cpp) verwaltet die elf Tasterpaare und ihre Anzeigen.

| Zuordnung im Quellcode | Aufgabe |
|---|---|
| GP0–3, GP6–7 | C, D und D1–D4 |
| GP4–5 | I²C mit der Standardbelegung des Pico-Builds |
| GP8–9 | Zwei Hauptrelais |
| GP10–23 | Sieben Weichen mit je zwei Impulsausgängen |
| GP24, GP26 | Anzeigen für C und D |
| PCF8575 · 0x20 und 0x21 | Je elf Taster für Durchfahrt (A) und Halt (B) |
| PCF8575 · 0x22 | Elf Haltepunktanzeigen und vier Fahrstrassenanzeigen |

> **Vor dem Nachbau**
> Die [Pinliste](src/PinConfig.cpp) beschreibt die Software. Beim ursprünglichen [Raspberry Pi Pico](https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf) sind GP23 (Schaltregler) und GP24 (VBUS-Erkennung) intern belegt. Für dieses Board müssen die beiden Signale vor dem Einsatz umgelegt und die Verdrahtung geprüft werden. Ein erfolgreicher Build prüft das nicht.

Die [ältere Anlagendokumentation](.doc/Technische%20Dokumentation.md) zeigt die Entstehung des Projekts. Für die veröffentlichte Pico-Version gelten die Dateien in `src/`.

## Lokal ausprobieren

Aus dem Projektverzeichnis mit Python 3 starten und [localhost:8000](http://localhost:8000/?lang=de) öffnen. Die Demo braucht keine Installation von JavaScript-Paketen.

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory webapp
```

Der Vergleichstest mit Node.js prüft alle sechs Betriebsarten gegen die Firmware und den Wechsel mit einem manuell gesetzten Haltepunkt. PlatformIO baut die Firmware ohne Upload.

```sh
node test/matrices.mjs
pio run -e pico
```

## Lizenz

Software und Simulator von Patric Aeberhard · [MIT](LICENSE)
