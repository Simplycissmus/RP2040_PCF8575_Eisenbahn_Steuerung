# Ein Stellwerk für die Modellbahn meines Vaters

Mein Vater hat seine Modellbahn mit Schaltern und Relais aufgebaut. Ich wollte, dass er mit einer einzigen Taste eine ganze Fahrstrasse stellen kann. Dafür habe ich die Steuerung für den RP2040 und einen Simulator geschrieben. Im Browser sieht man, was unter der Anlage hinter den Kabeln verschwindet.

**[Stellwerk ausprobieren](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/)** · [Firmware](src/) · [Schaltlogik im Test](test/matrices.mjs)

*An RP2040 controller for my father's model railway. Try the seven turnouts and eleven stop points in your browser. The simulator works offline and never connects to the layout.*

![Stellwerk mit Fahrstrasse D4 und manuell freigegebenem Haltepunkt 3](docs/stellwerk.png)

## Eine Fahrt in drei Tastendrücken

1. **Einschalten** bringt das Stellwerk in die Grundstellung C. Nur W6 steht auf Abzweig.
2. **D2** stellt die erste Fahrstrasse für diesen Vergleich. Schau auf W2, W6 und W7.
3. **D4** schaltet genau diese drei Weichen um. Die anderen vier bleiben stehen.

Für einen zweiten Versuch gib Haltepunkt 3 mit der A-Taste frei. Wechsle zwischen D1 und D4. Der Haltepunkt bleibt grün, bis du ihn mit B auf Halt stellst oder mit C oder D die entsprechende Grundbelegung lädst. Die Taste D heisst im Code `T_OP`.

Der Simulator zeigt die angeforderten Stellungen. Eine klemmende Weiche oder einen Zug auf dem Gleis könnte er nicht erkennen. Die separate Konsole ist nur zur Orientierung eingezeichnet.

## Von der Taste zum Relais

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

Die [ältere Anlagendokumentation](.doc/Technische%20Dokumentation.md) zeigt die Entstehung des Projekts. Für den aktuellen Stand der Software gelten die Dateien in `src/`.

## Lokal ausprobieren

Aus dem Projektverzeichnis mit Python 3 starten und [localhost:8000](http://localhost:8000/) öffnen. Die Demo braucht keine Installation von JavaScript-Paketen.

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
