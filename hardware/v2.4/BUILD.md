# Reproducing CarrierBoard V2.4

**Unbuilt engineering prototype. Fabrication review is open.** This is a guide to the controller board. The layout in service is [V2.3](../REVIEW.md). The external drivers, power supplies, track wiring and mechanical control desk are specific to that railway. They are outside the design.

[Board and limits](README.md) · [Schematic](CarrierBoardV24.pdf) · [Pin-by-pin wiring](WIRING.md) · [Bench firmware](../../bench/v24/) · [Open checks](#what-still-blocks-fabrication)

## Start without a PCB

Use a full checkout. Open [CarrierBoardV24.kicad_pro](CarrierBoardV24.kicad_pro) in KiCad 10 with the adjacent library tables. Leave the original V2.3 files in place for the comparison. From the repository root, with Python 3.11, Node.js, a C++17 compiler and PlatformIO Core installed, run

```sh
python3 test/rebuild_guide.py
sh test/bench.sh
sh test/routes.sh
node test/matrices.mjs
pio run -d bench/v24 -e bench-v24
pio run -e esp32s3
```

The first command checks the reference design, the V2.4 interfaces, the recorded KiCad file hashes, component list and [wiring map](WIRING.md). The next three exercise the bench program with a simulated bus and compare the application logic to the browser tables. The last two compile separate programs. Neither flashes a board. See [native KiCad checks](README.md#what-was-checked) for ERC and DRC.

## Parts by position

38 fitted positions on a 190 × 40 mm board, six copper layers, 1.6 mm nominal thickness. The three rear capacitors need space below the board. Use the notch at the bottom and the USB port at the right as orientation marks when reading the [top view](../../webapp/carrier-v24-bare.png).

**In design** means the MPN is present in the KiCad files. **Candidate** means a proposed part for that position, still requiring an independent check of the datasheet, land pattern and orientation. These tables are for selection and review only. No substitutions have been qualified.

| Qty | References | KiCad value | Side | MPN in design | Package and orientation |
| ---: | --- | --- | --- | --- | --- |
| 1 | U3 | ESP32-S3-WROOM-1-N8 | front | ESP32-S3-WROOM-1-N8 | 8 MB flash, no PSRAM. Antenna over the opening. Check exposed pad and paste. |
| 3 | U1 U2 U4 | PCF8575DBR | front | PCF8575DBR | SSOP-24, 0.65 mm pitch. Check pin 1 on each. |
| 1 | VR1 | AP7361C-33ER-13 | front | AP7361C-33ER-13 | SOT223R. Pad 1 GND, 2 and tab OUT, 3 IN. Keep the ER suffix. |
| 2 | F1 F2 | 0805L075WR | front | 0805L075WR | Resettable fuses. Leave the old zero-ohm links out. |
| 2 | D1 D2 | SS14-E3/61T | front | SS14-E3/61T | SMA. Both cathode bands face pad 1 on VIN_OR. |
| 1 | SW1 | B3U-1000P | front | B3U-1000P | Momentary reset, EN to ground. |
| 1 | J_USB1 | TYPE-C-31-M-12 | front | TYPE-C-31-M-12 | Check the HRO drawing, board edge, posts and shell tabs. |

| Qty | References | KiCad value | Side | Candidate | Package and selection note |
| ---: | --- | --- | --- | --- | --- |
| 4 | C1 C2 C3 C4 | 100nF | front | CC0805KRX7R9BB104 | 0805, Yageo |
| 1 | C5 | 22uF | front | CL21A226MAQNNNE | 0805, Samsung, VIN_OR |
| 2 | C6 C9 | 10uF | front | CL21A106KAYNNNE | 0805, Samsung, 3.3 V rail |
| 1 | C7 | 1uF | front | CL10A105KB8NNNC | 0603, Samsung, EN delay |
| 1 | C8 | 100nF | front | CC0603KRX7R9BB104 | 0603, Yageo, module |
| 3 | C10 C11 C12 | 100nF | back | CC0603KRX7R9BB104 | 0603, Yageo, expanders |
| 2 | R1 R3 | 4.7k | front | 0805W8F4701T5E | 0805, UNI-ROYAL, SDA/SCL |
| 2 | R2 R4 | 10k | front | 0805W8F1002T5E | 0805, UNI-ROYAL, EN/BOOT |
| 1 | R5 | 1k | front | 0805W8F1001T5E | 0805, UNI-ROYAL, LED5 |
| 2 | R_CC1 R_CC2 | 5.1k | front | 0805W8F5101T5E | 0805, UNI-ROYAL, separate USB-C CC pull-downs |
| 1 | LED5 | GREEN | front | APT2012LZGCK | 0805, Kingbright. Cathode on pad 1 to R5. Confirm brightness at the actual current. |
| 1 | J1 | W11+LED | front | SSQ-105-01-G-D | Samtec 2 × 5 socket |
| 1 | J2 | J2a / 5V IN | front | SSQ-104-01-G-S | Samtec 1 × 4 socket |
| 1 | J3 | J3b / RL1 + RL2 | front | TSW-102-07-G-S | Samtec 1 × 2 male |
| 1 | J4 | HP_TASTER | front | SSQ-110-01-G-D | Samtec 2 × 10 socket |
| 1 | J5 | TAST+LED | front | SSQ-110-01-G-D | Samtec 2 × 10 socket |
| 1 | J6 | WEICHEN | front | SSQ-110-01-G-D | Samtec 2 × 10 socket |
| 1 | J7 | J_BRK / NC 3V3 GND | front | TSW-103-07-G-S | Samtec 1 × 3 male, pin 1 unused |

The remaining 11 footprints need no purchased component. Leave the JP1 solder bridge open for normal boot. TP1–TP8 are bare test pads. MH1 and MH2 are mounting holes for M2 hardware.

### Check the choices before layout sign-off

- For all ceramic capacitors, verify voltage rating and **effective** capacitance under bias, tolerance and temperature. See Samsung’s [22 µF](https://product.samsungsem.com/mlcc/CL21A226MAQNNN.do), [10 µF](https://product.samsungsem.com/mlcc/CL21A106KAYNNN.do) and [1 µF](https://product.samsungsem.com/mlcc/CL10A105KB8NNN.do) series pages. Compare C5/C6 to the fixed-output circuit and pin table in the [AP7361C datasheet, pp. 1–2 and selection table p. 13](https://www.diodes.com/datasheet/download/AP7361C.pdf).
- Compare the [Vishay band and SMA outline](https://www.vishay.com/docs/88746/ss12.pdf) and the [Kingbright marking and pad drawing](https://www.kingbrightusa.com/images/catalog/spec/apt2012lzgck.pdf) to the actual packages. The checker could establish the diode nets but could not independently confirm D1/D2 land markings.
- All seven cable headers have 2.54 mm pitch and 1 mm nominal drills. Compare posts and finished holes, square tail diagonals, mating depth, body widths and cable exit against the actual connectors. [SSQ 2 × 5](https://www.samtec.com/products/ssq-105-01-g-d), [1 × 4](https://www.samtec.com/products/ssq-104-01-g-s) and [2 × 10](https://www.samtec.com/products/ssq-110-01-g-d) need male mates. [TSW 1 × 2](https://www.samtec.com/products/tsw-102-07-g-s) and [1 × 3](https://www.samtec.com/products/tsw-103-07-g-s) need female mates. Label both ends of each cable. Check pin 1 by continuity instead of relying on wire colours or ribbon convention.

## Follow one wire

Take button A for stop 3. In the [component-side map](WIRING.md), J4 pin 15 is the right contact on row eight. The switch closes to a separate common logic ground. The input goes to U1 at 0x20, P02. Its matching indicator comes from U4 at 0x22, P02, on J5 pin 9. The indicator needs an external current-limited circuit. J4 contains **no ground**, and J5 contains **no 3.3 V supply**. The button and light are separate signals.

J2 pin 1 is the **only** power input on that header. Pins 2 and 3 are 3.3 V outputs with no established spare capacity. A shifted plug can put 5 V on the 3.3 V rail. Never feed the board through J7. Keep J3 and J6 off the bench until independent drivers have been verified.

## What still blocks fabrication

- [ ] **USB and stackup.** The long pair on In2 crosses breaks in the adjacent ground pours. Inspect In1 near x = 169.85 mm (EN) and In3 near x = 223 and 229.21 mm (VIN_OR and VBUS_RAW), in KiCad coordinates. Rework the return path and verify the impedance against the fabricator’s actual stackup. Espressif specifies [90 Ω differential ±10% with a continuous reference](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html). Review ESD, input inrush and both cable orientations.
- [ ] **Power and faults.** Define the peak 3.3 V demand, concurrent indicator load and cable drop. Espressif’s [supply recommendation](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html) covers the ESP32-S3. Budget the rest separately. Verify the regulator’s dissipation, diode current, fuse trip curves, PCB copper and USB current entitlement. A fuse hold rating does not set an operating limit.
- [ ] **Reset and loads.** Document a specific external driver, common return, input levels, inactive bias, hardware enable and independent maximum pulse duration for the actual loads. Verify power-up, brownout, missing I²C devices and stalled firmware with a dummy load. The application requests C twice during startup. Direct coil, motor, lamp or track connections are unsafe.
- [ ] **Mechanical and RF.** Confirm the routed opening, cutter radius, board tolerances, antenna clearance, connector fit, backside parts and support for the long board. The nominal antenna edge margin is only about 0.1 mm. Check fit before relying on the cutout. RF performance needs a real installation if radio is used.
- [ ] **Parts and placement.** Finalise manufacturer selections in both source files. Resolve package and polarity checks. Review the actual placement preview for U1/U2/U3/U4, D1/D2, VR1, LED5 and J_USB1, including the back of the board. Keep the reviewed revision and manufacturing files together. Recheck after substitutions.

The [recorded checks](validation.json) apply to the unchanged layout. The parts above do not change the CAD data. Only 11 of 39 counted positions contain manufacturer codes. One of the 28 gaps is JP1, which needs no part. No board has been produced to validate the choices.

## Bench plan after design review

This procedure describes a future prototype. **Disconnect every field cable, all drivers and loads before powering, programming or resetting.** Software cannot control what the pins do during reset. Use appropriate current limiting and a single verified 5 V source. Do not connect a second source to obtain serial output.

1. With power removed, inspect both sides against the schematic. Check polarity, solder bridges, open JP1, isolation between supply rails and continuity of ground. Resolve any unexpected low resistance before applying power.
2. On a current-limited bench, log input current and voltage. Check TP7 (VIN_OR, after the selected input diode), TP5 (3.3 V), TP3 (EN) and TP4 (BOOT) against TP6 or TP8 (GND). EN and BOOT should settle high in normal operation. Stop on unexpected current, heating, unstable voltage or reset loops. Test each input separately.
3. Start with the [separate bench program](../../bench/v24/src/main.cpp). Its project directory is `bench/v24`. Use the upload task **in that directory only** for a reviewed, isolated prototype with its own verified USB port. A normal application upload from the repository root can issue turnout commands. For manual [ESP32-S3 download mode](https://docs.espressif.com/projects/esptool/en/latest/esp32s3/advanced-topics/boot-mode-selection.html), GPIO0 must be low across reset and GPIO46 low or floating. JP1 connects BOOT to ground, SW1 resets EN. Return JP1 to open for normal boot. Make solder changes only with power removed.
4. Monitor USB serial at 115200. The program polls only 0x20, 0x21 and 0x22 every three seconds at 100 kHz with no data bytes. Expect three ACKs. An ACK establishes address response only. It cannot identify a part, detect two devices sharing one address or prove the output path. Inspect TP1 (SDA) and TP2 (SCL) for rise times and errors before testing at the application’s 400 kHz.
5. Only after these checks, test the application with **loads still disconnected**. It retains the V2.3 pin map and banner, including a startup RGB sweep on the now unused GPIO45. Confirm all keys and indicator signals with test equipment. Record reset waveforms, repeat C requests, actual pulse lengths, supply dips and temperatures before considering any live driver test.

Record the board revision, installed parts, firmware commit, instruments, limits, waveforms and observed results. The installed V2.3 is evidence for the earlier design only.
