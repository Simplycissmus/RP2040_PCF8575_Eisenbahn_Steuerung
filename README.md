# A signal box for my father’s model railway

**English** · [Deutsch](README.de.md)

My father built his model railway with relays and switches. The switches make a very satisfying click. Those stayed. Underneath the desk, we ended up designing our own circuit board.

Our first controller used a **Raspberry Pi Pico**. My father’s railway now runs on **CarrierBoard V2.3**, our own 190 × 40 mm board. We designed it in KiCad and had it manufactured and assembled. An **ESP32-S3** sits at its centre, with three PCF8575 I/O expanders to its left.

[![KiCad view of our CarrierBoard V2.3 with the desk connectors on the left and USB-C on the right](webapp/carrier-v23.png)](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/#hardware)

**[Explore the board](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/#hardware)** · [Try the Pico simulator](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/#simulator) · [Pico firmware](src/)

## What happens when my father presses A3?

The button signal arrives at connector J4. The first port expander, U1, reads it. The ESP32-S3 picks it up over I²C and tells U4 to light the green indicator for stop point 3 through J5. A separate connector, J6, carries the commands for turnouts W1 to W7.

## Two generations, one surprising difference

Select D2, set stop point 3 to green with its A button, then select D4. What should the light do?

| Version | Stop point 3 after the change |
|---|---|
| Pico firmware and the simulator here | Stays green. The route preserves the manual setting. |
| CarrierBoard V2.3 firmware | Returns to stop. Selecting a route reloads the D preset. |

This repository contains the Pico source code and a tour of the later board. The ESP32-S3 firmware and manufacturing files are outside this release.

[![The signal box with route D4 selected and stop point 3 manually set to clear](docs/signal-box.png)](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/)

## Try the Pico simulator

1. **Switch on.** The desk starts in mode C. Only turnout W6 takes the diverging track.
2. **Select D2.** Look at W2, W6 and W7.
3. **Select D4.** Those three turnouts change position. The other four stay put.

Now press **A** at stop point 3 to set it to clear. Switch between D1 and D4. The light stays green until you press **B** for stop or load a preset with C or D. The operating mode button D is labelled `T_OP` on the desk.

That last detail caught me out. The first simulator reset the lights on every route change. The Pico firmware preserves manual settings. The [regression test](test/matrices.mjs) now checks that behaviour.

The simulator runs entirely in your browser. It shows commanded positions and has no connection to the railway. It cannot detect a jammed turnout or an occupied track. The separate console is simulated so you can see how its controls relate to the desk.

## Pico version · From a button to a relay

The [state manager](src/StateManager.cpp) selects the mode. The [turnout controller](src/Weichensteuerung.cpp) pulses the relays for each route. The [stop controller](src/Haltepunktsteuerung.cpp) handles eleven pairs of buttons and their indicators.

| Firmware assignment | Function |
|---|---|
| GP0–3, GP6–7 | C, D and D1–D4 buttons |
| GP4–5 | I²C on the default Pico build |
| GP8–9 | Track power and direction relays |
| GP10–23 | Seven turnouts, two pulse outputs each |
| GP24, GP26 | C and D indicators |
| PCF8575 · 0x20 and 0x21 | Eleven clear buttons (A) and eleven stop buttons (B) |
| PCF8575 · 0x22 | Eleven stop point indicators and four route indicators |

> **Before wiring a board**
>
> The [pin configuration](src/PinConfig.cpp) describes the software. The original [Raspberry Pi Pico](https://datasheets.raspberrypi.com/pico/pico-datasheet.pdf) uses GP23 for its switching regulator and GP24 for VBUS detection. Remap those two signals and check the wiring for your board before use. A successful build cannot verify the physical connections.

The [original design notes in German](.doc/Technische%20Dokumentation.md) document the history of the layout. See [the current source](src/) for the Pico implementation.

## Run it locally

From the repository root, start a local server with Python 3 and open [localhost:8000](http://localhost:8000/). The static simulator needs no JavaScript packages. You can switch between English and German without losing the current route or stop settings.

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory webapp
```

Use Node.js to compare all six modes with the firmware. The PlatformIO command builds the firmware without uploading it to a board.

```sh
node test/matrices.mjs
pio run -e pico
```

## Licence

Software and simulator by Patric Aeberhard · [MIT](LICENSE)
