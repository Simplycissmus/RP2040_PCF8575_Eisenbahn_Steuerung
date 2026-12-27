# Reproducing CarrierBoard V2.4

**V2.4 RC1 · unbuilt logic board. Fabrication review remains open.** This is a guide to the controller board. The layout in service is [V2.3](../REVIEW.md). The external drivers, power supplies, track wiring and mechanical control desk are specific to that railway. They are outside the design.

[Board and limits](README.md) · [Schematic](CarrierBoardV24.pdf) · [Pin-by-pin wiring](WIRING.md) · [Bench firmware](../../bench/v24/) · [Open checks](#what-still-blocks-fabrication)

## Start without a PCB

Use a full checkout. Open [CarrierBoardV24.kicad_pro](CarrierBoardV24.kicad_pro) in KiCad 10 with the adjacent library tables. Leave the original V2.3 files in place for the comparison. From the repository root, with Python 3.11, Node.js, a C++17 compiler and PlatformIO Core installed, run

```sh
python3 test/rebuild_guide.py
python3 test/usb_reference.py
sh test/bench.sh
sh test/routes.sh
node test/matrices.mjs
pio run -d bench/v24 -e bench-v24
pio run -e carrier24
```

The checks cover file hashes, cable mapping, the component list, USB return paths, simulated bus failures, a timer test without the main loop and the route tables. The last two commands compile separate programs. Neither flashes a board. See the [KiCad checks](README.md#what-was-checked) and [engineering report](ENGINEERING.md) for limits.

**Select the right target.** Use `bench-v24` in the bench directory for first power. The root default `carrier24` is the N16R2 application. The optional `esp32s3` target is exclusively for the earlier 8 MB V2.3 and can move all seven turnouts on startup. The browser simulator still demonstrates V2.3.

## Parts by position

The board measures 190 × 40 mm with six copper layers, 1.6 mm nominal thickness and three M2 supports. There are **62 fitted components** and one unused socket position. Allow clearance below for three capacitors and 18 resistors. View the [front](../../webapp/carrier-v24.png) and [back](../../webapp/carrier-v24-back.png). Renders are illustrative. Use the CAD pads to establish orientation.

The MPNs below match the schematic and layout. J2 is **DNP** (do not populate). Purchasability, material substitutions, package variants, orientation and actual land patterns require review. This list is not a pick-and-place file.

| Qty | References | KiCad value | Side | MPN in design | Package and orientation |
| ---: | --- | --- | --- | --- | --- |
| 1 | U3 | ESP32-S3-WROOM-1-N16R2 | front | ESP32-S3-WROOM-1-N16R2 | 16 MB flash, 2 MB Quad PSRAM. Antenna over the opening. Check exposed pad and paste. |
| 3 | U1 U2 U4 | PCF8575DBR | front | PCF8575DBR | SSOP-24, 0.65 mm pitch. Check pin 1 on each. |
| 1 | VR1 | AP7361C-33ER-13 | front | AP7361C-33ER-13 | SOT223R. Pad 1 GND, 2 and tab OUT, 3 IN. Keep the ER suffix. |
| 2 | F1 F2 | 0805L075WR | front | 0805L075WR | Resettable fuses. Leave the old zero-ohm links out. |
| 2 | D1 D2 | SS14-E3/61T | front | SS14-E3/61T | SMA. Both cathode bands face pad 1 on VIN_OR. |
| 2 | SW1 SW2 | B3U-1000P | front | B3U-1000P | SW1 reset, SW2 boot. |
| 1 | U5 | TPS22919DCKR | front | TPS22919DCKR | SC70-6, USB supply ramp |
| 1 | U6 | USBLC6-2SC6 | front | USBLC6-2SC6 | SOT-23-6, data ESD |
| 1 | J_USB1 | TYPE-C-31-M-12 | front | TYPE-C-31-M-12 | Check the HRO drawing, board edge, posts and shell tabs. |

| Qty | References | KiCad value | Side | MPN in design | Package and selection note |
| ---: | --- | --- | --- | --- | --- |
| 4 | C1 C2 C3 C4 | 100nF | front | CC0805KRX7R9BB104 | 0805, Yageo |
| 1 | C5 | 22uF | front | CL21A226MAQNNNE | 0805, Samsung, VIN_OR |
| 2 | C6 C9 | 10uF | front | CL21A106KAYNNNE | 0805, Samsung, 3.3 V rail |
| 3 | C7 C13 C14 | 1uF | front | CL10A105KB8NNNC | 0603, Samsung, EN and both inputs |
| 1 | C8 | 100nF | front | CC0603KRX7R9BB104 | 0603, Yageo, module |
| 3 | C10 C11 C12 | 100nF | back | CC0603KRX7R9BB104 | 0603, Yageo, expanders |
| 2 | R1 R3 | 4.7k | front | 0805W8F4701T5E | 0805, UNI-ROYAL, SDA/SCL |
| 2 | R2 R4 | 10k | front | 0805W8F1002T5E | 0805, UNI-ROYAL, EN/BOOT |
| 18 | R6 R7 R8 R9 R10 R11 R12 R13 R14 R15 R16 R17 R18 R19 R20 R21 R22 R23 | 4.7k | back | 0603WAF4701T5E | 0603, active-high signal pull-downs |
| 2 | R24 R25 | 22R | front | 0603WAF220JT5E | 0603, USB series termination |
| 1 | R5 | 1k | front | 0805W8F1001T5E | 0805, UNI-ROYAL, LED5 |
| 2 | R_CC1 R_CC2 | 5.1k | front | 0805W8F5101T5E | 0805, UNI-ROYAL, separate USB-C CC pull-downs |
| 1 | LED5 | GREEN | front | APT2012LZGCK | 0805, Kingbright. Cathode on pad 1 to R5. Confirm brightness at the actual current. |
| 1 | J1 | W11+LED | front | SSQ-105-01-G-D | Samtec 2 × 5 socket |
| 1 | J2 | J2a / 5V IN | front | SSQ-104-01-G-S | **DNP**. Legacy socket reference only. Solder fixed wires. |
| 1 | J3 | J3b / RL1 + RL2 | front | TSW-102-07-G-S | Samtec 1 × 2 male |
| 1 | J4 | HP_TASTER | front | SSQ-110-01-G-D | Samtec 2 × 10 socket |
| 1 | J5 | TAST+LED | front | SSQ-110-01-G-D | Samtec 2 × 10 socket |
| 1 | J6 | WEICHEN | front | SSQ-110-01-G-D | Samtec 2 × 10 socket |
| 1 | J7 | J_BRK / NC 3V3 GND | front | TSW-103-07-G-S | Samtec 1 × 3 male, pin 1 unused |

The remaining 14 footprints need no purchased component. Leave the JP1 solder bridge open for normal boot. TP1–TP10 are bare test pads. MH1, MH2 and MH3 are mounting holes for M2 hardware.

### Check the choices before layout sign-off

- For all ceramic capacitors, verify voltage rating and **effective** capacitance under bias, tolerance and temperature. See Samsung’s [22 µF](https://product.samsungsem.com/mlcc/CL21A226MAQNNN.do), [10 µF](https://product.samsungsem.com/mlcc/CL21A106KAYNNN.do) and [1 µF](https://product.samsungsem.com/mlcc/CL10A105KB8NNN.do) series pages. Compare C5/C6 to the fixed-output circuit and pin table in the [AP7361C datasheet, pp. 1–2 and selection table p. 13](https://www.diodes.com/datasheet/download/AP7361C.pdf).
- Compare the [Vishay band and SMA outline](https://www.vishay.com/docs/88746/ss12.pdf) and the [Kingbright marking and pad drawing](https://www.kingbrightusa.com/images/catalog/spec/apt2012lzgck.pdf) to the actual packages. The checker could establish the diode nets but could not independently confirm D1/D2 land markings.
- All seven cable headers have 2.54 mm pitch and 1 mm nominal drills. Compare posts and finished holes, square tail diagonals, mating depth, body widths and cable exit against the actual connectors. [SSQ 2 × 5](https://www.samtec.com/products/ssq-105-01-g-d) and [2 × 10](https://www.samtec.com/products/ssq-110-01-g-d) need male mates. [TSW 1 × 2](https://www.samtec.com/products/tsw-102-07-g-s) and [1 × 3](https://www.samtec.com/products/tsw-103-07-g-s) need female mates. Label both ends of each cable. Physically key the three identical 2 × 10 harnesses at the cable guide and label both ends. Verify each pin by continuity. A shifted or exchanged harness can short an output. Support the board while mating connectors.

## Follow one wire

Take button A for stop 3. In the [component-side map](WIRING.md), J4 pin 15 is the right contact on row eight. The switch closes to a common logic return wired separately to J5 pad 2. The input goes to U1 at 0x20, P02. Its matching indicator comes from U4 at 0x22, P02, on J5 pin 9. The indicator needs an external current-limited circuit. J4 contains **no ground**, and J5 contains **no 3.3 V supply**. The button and light are separate signals.

J2 pin 1 is the **only** power input on that header. Pins 2 and 3 are 3.3 V outputs with no established spare capacity. A shifted plug can put 5 V on the 3.3 V rail. Never feed the board through J7. Keep J3 and J6 off the bench until independent drivers have been verified.

**Build J2 as a fixed pigtail.** Leave the socket out. With power disconnected, solder the positive conductor to pad 1 and return to pad 4. Use an insulated, strain-relieved, polarised two-contact inline connector, with recessed source contacts. Mark both ends and check polarity by continuity. Fit a separate captive wire to pad 2 only if indicator power is needed. Insulate unused pads. Never plug a loose four-wide supply harness into this pattern. Existing V2.3 cable positions remain the same, but the recommended J2 termination has changed.

## What still blocks fabrication

1. Check the [design limits](ENGINEERING.md), actual stackup and impedance, connector drawings and board tolerances. Check the antenna clearance, 1 mm inside corner radius and three supports. Keep metal and cables away from the antenna.
2. Confirm exact packages, capacitor bias curves, diode bands and 3D clearances. Check both sides and all 17 [unverified orientations](validation.json) against the actual placement preview or hand assembly plan. Check U3 exposed pad, stencil and via treatment. Keep J2 and JP1 open, and do not silently substitute the regulator or memory variant.
3. Record the exact revision, reviewed fabrication files and any placement corrections before releasing a prototype. No order package is provided. A working V2.3 cannot validate this layout.

## Bench plan after design review

**Remove every driver and load.** Use a single isolated, current-limited 5 V source within the [input limits](ENGINEERING.md). Both USB and J2 are cold-connect only. Remove the unused feed completely. Never connect a powered USB host to a J2-powered board.

1. With power off inspect both sides, check JP1 open and verify positive, ground and 3.3 V isolation. Inspect the J2 joints under magnification. Check for a bridge from J2.1 to J2.2 before applying power. Verify the pigtail by continuity. Do not proceed with any unexplained low resistance.
2. Start unloaded. Log current, TP7 (VIN_OR), TP5 (3.3 V), TP3 (EN) and TP4 (GPIO0) against TP6 or TP8. EN and GPIO0 should settle high in normal boot. Stop on heating, low voltage, excessive current or reset loops. Repeat with the second input separately. Scope the ramp and rail excursions.
3. Use the [bench program](../../bench/v24/src/main.cpp) only on a reviewed, isolated prototype. For USB programming use a switched, current-limited USB fixture with data. For [manual download mode](https://docs.espressif.com/projects/esptool/en/latest/esp32s3/advanced-topics/boot-mode-selection.html), hold SW2, tap and release SW1, then release SW2. GPIO46 is unconnected. TP9 is RX and TP10 TX from the module’s perspective. Use a 3.3 V UART adapter with a common return and its supply wire disconnected. Do not back-power an unpowered board through data lines.
4. Read USB serial at 115200. Expect 16,777,216 flash bytes and a nonzero PSRAM heap (nominal 2 MiB). Look for three ACKs at 0x20, 0x21 and 0x22 every three seconds. Check SDA on TP1 and SCL on TP2 at 100 kHz. An ACK cannot verify device identity, duplicate addresses, expander reset or output states.
5. Still without drivers, load the V2.4 application. Verify no route on startup, reset or a held key. Release all keys and press C deliberately. Compare logic waveforms with the route tables. Check timer expiry with blocked serial, bus loss, resets, repeat presses and dummy input loads. A missing address must inhibit the controller. Check LED current, supply minima and steady-state temperature.
6. Qualify the independent driver inhibition, glitch rejection, interlock and pulse limit with dummy loads before considering any actuator. Log actual limits, installed parts, firmware commit and instruments. The software timer cannot guarantee a safe pulse during a hardware fault.
