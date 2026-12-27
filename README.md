# A signal box for my father’s model railway

**English** · [Deutsch](README.de.md)

My father built his model railway with switches and relays. I wanted him to be able to set an entire route with a single button. He kept his switches. I wrote the RP2040 firmware and a simulator that lets you see what usually happens under the layout.

**[Try the control desk in your browser](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/)** · [Firmware](src/) · [Route tests](test/matrices.mjs)

[![The signal box with route D4 selected and stop point 3 manually set to clear](docs/signal-box.png)](https://simplycissmus.github.io/RP2040_PCF8575_Eisenbahn_Steuerung/)

## Three button presses

1. **Switch on.** The desk starts in mode C. Only turnout W6 takes the diverging track.
2. **Select D2.** Look at W2, W6 and W7.
3. **Select D4.** Those three turnouts change position. The other four stay put.

Now press **A** at stop point 3 to set it to clear. Switch between D1 and D4. The light stays green until you press **B** for stop or load a preset with C or D. The operating mode button D is labelled `T_OP` on the desk.

That last detail caught me out. The first simulator reset the lights on every route change. The firmware preserves manual settings. The [regression test](test/matrices.mjs) now checks that behaviour.

The simulator runs entirely in your browser. It shows commanded positions and has no connection to the railway. It cannot detect a jammed turnout or an occupied track. The separate console is simulated so you can see how its controls relate to the desk.

## From a button to a relay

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

The [original design notes in German](.doc/Technische%20Dokumentation.md) document the history of the layout. See [the current source](src/) for the implemented behaviour.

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
