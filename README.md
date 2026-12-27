# A signal box for my father’s model railway

[**Try the simulator**](https://simplycissmus.github.io/model-railway-controller/#simulator) · [Explore the connectors](https://simplycissmus.github.io/model-railway-controller/#hardware) · [Hardware review](hardware/REVIEW.md) · [Deutsch](README.de.md)

My father likes the click of the switches on his control desk. So do I. We kept the switches.

I used a Raspberry Pi Pico to test whether one button could set an entire route. Once that worked, the hard part was keeping track of the wires. I drew a long, narrow carrier in KiCad and had it made by JLCPCB. **CarrierBoard V2.3 with an ESP32-S3** now runs my father’s railway. The board gives the desk wiring a permanent home.

[![KiCad rendering of the 190 × 40 mm carrier with the desk connectors at the left and USB-C at the right](webapp/carrier-v23.png)](https://simplycissmus.github.io/model-railway-controller/#hardware)

**Seven turnouts · Eleven stops · Six modes · Three PCF8575 expanders**

> [!WARNING]
> This is a working installation with a **reference layout**. The archived schematic disagrees with the PCB. The parts list describes the layout only. Read [what I would change before building another one](hardware/REVIEW.md). There is no order package.

## What I would change today

I’d start by taking a piece out. The **unbuilt V2.4** leaves an opening under the antenna and keeps all 76 cable contacts in place. [Switch between the bare board and the parts](https://simplycissmus.github.io/model-railway-controller/#study) or [open the KiCad study and its limits](hardware/v2.4/).

**Exploring a rebuild?** Start with the [parts and bench guide](hardware/v2.4/BUILD.md) and [connector map](hardware/v2.4/WIRING.md). The [bench program](bench/v24/) checks three I²C addresses without calling the turnout logic. The external drivers and field wiring need their own design.

## Who turned the light red?

<img src="webapp/desk.jpg" alt="My father’s control desk with the track diagram on the left and the buttons on the right" width="640">

1. [Switch on the virtual desk](https://simplycissmus.github.io/model-railway-controller/#simulator) and select **D2**.
2. Press **A** at stop **3**. The green indicator lights up.
3. Select **D4**. Turnouts **W2, W6 and W7** change direction. Stop 3 goes red again.

The [Pico prototype](legacy/pico/) kept the manual setting. The [S3 state machine](src/firmware/StateManager.cpp) reapplies the D stop pattern for every D route. I run the C++ code on a computer to generate the simulator’s [output tables](webapp/routes.js). The browser displays commanded positions. It does not read a train’s location, sense turnout movement or connect to the railway.

## Follow one button through the board

| Stage | What happens at stop 3 |
| --- | --- |
| Desk | Pressing A brings the input on J4 pad 15 low. |
| Input | U1 reads T_3A on P02 at I²C address 0x20. U2 reads the B buttons at 0x21. |
| Controller | U3 sees the falling edge and requests the green indicator. |
| Output | U4 at 0x22 pulls L_3A low on P02. The wire returns to the desk via J5 pad 9. |

[Trace the signal on the PCB](https://simplycissmus.github.io/model-railway-controller/#hardware) or inspect the [ROM map](src/firmware/pins_config_embedded.cpp). The [KiCad layout](hardware/CarrierBoardV2.kicad_pcb) contains the pad numbers. Connector orientation and external driver circuitry need separate checks.

## Run it locally

From the repository root, serve the simulator with Python 3 and visit [localhost](http://127.0.0.1:8000/). Switch between English and German without losing the route.

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory webapp
```

To reproduce the checks, use Python 3, a C++17 compiler, Node.js and PlatformIO.

```sh
python3 test/layout.py         # ROM signals, pads, connector map and parts list
sh test/routes.sh              # compile the S3 logic and compare all six modes
node test/matrices.mjs         # exercise the browser tables against firmware
pio run -e esp32s3             # compile only
```

After reviewing a deliberate change, use `python3 test/layout.py --write` and `sh test/routes.sh --write` to regenerate the affected files. CI checks the generated files before publishing Pages.

## Firmware scope

The [standalone firmware](src/firmware/) uses the physical buttons, serial diagnostics and the bundled V2.3 pin map. It targets the 8 MB flash configuration without PSRAM. The private installation also has network maintenance features. This distribution omits Wi-Fi, web control, stored overrides and OTA. It builds independently and has not been flashed to the installed board.

**Keep loads disconnected during bring-up.** Boot commands mode C and can pulse all seven turnouts, including when the lamp test finishes. The one-second timeout is serviced in software. The PCB exposes logic signals and requires suitable external drivers. Do not connect a coil, motor or track power to a GPIO. This hobby project has no railway safety function.

[MIT licence](LICENSE) · [Design review and part index](hardware/REVIEW.md) · [Project notebook](https://aeberhard.ai/)
