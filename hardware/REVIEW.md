# CarrierBoard V2.3 · What I would change

[The project](../README.md) · [Connector explorer](https://simplycissmus.github.io/model-railway-controller/#hardware) · [Layout parts](layout-parts.csv)

The board solved a wiring problem. The most useful improvement now would be to make it harder to plug a cable into the wrong place. I would keep the desk, connector positions where practical, ESP32-S3 and three expanders.

**Reference only. Do not order from this snapshot.** My father uses a V2.3 carrier. I could not establish a chain from this exact source tree through final Gerbers and placement files to the fitted parts. A working board does not establish that another assembly will match it.

## What the files actually say

The [PCB](CarrierBoardV2.kicad_pcb) and [project settings](CarrierBoardV2.kicad_pro) are the layout reference. The six-layer board measures 190 × 40 mm. The [schematic in reference/](reference/CarrierBoardV2.kicad_sch) is deliberately separated. **Never update the layout from it.** The title says 2.0, the silk carries both V2.3 and V1.0, and the references include J_PWR in the schematic versus J_BRK in the layout.

| Check | Result and limits |
| --- | --- |
| KiCad 10.0.8 PCB DRC with project rules | 0 errors, 0 unconnected items, 16 library warnings. Several rules are ignored in the project, including missing courtyards. A single pad named as a net can still be useless. |
| Historical schematic ERC | 52 errors for unconnected pins and 152 warnings. |
| Hardware plugin, schematic to layout | 54 matching pad/net names and 162 differences across 216 comparisons. These include open and renamed nets. They are not 162 proven faults in the installed unit. For example, C2 pad 2 is +3V3 on the schematic and GND on the PCB. |
| Hardware plugin, catalog pin check | 51 comparisons on 11 of 21 declared parts, no pin errors in that subset. Connector mating, exact driver loads and physical orientation remain open. |
| ROM to copper | [Automated comparison](../test/layout.py) matches all 61 named control signals to a device pad and one connector pad. It also checks the address straps, I²C and USB assignments. This is independent of the schematic. |
| Procurement | Manufacturer part numbers covered 21.1% of 38 eligible footprints. [The CSV](layout-parts.csv) indexes 54 footprint references including test points. It is unsuitable as a purchasing BOM. The assembly stock check also flagged SW1 at review time. |

The plugin’s initial preflight failed. Fifteen checks lacked the native KiCad tools in their runtime. The native DRC, ERC and the affected plugin scripts were run separately with KiCad 10.0.8. Missing ratings, supply and thermal data still prevent an electrical sign-off. No fabrication or assembly files are released.

## Before another spin

### 1. Fix the drawing and the harness first

Rebuild one schematic from the reviewed pad map. Verify power, ground, EN, USB, expanders and all cable ends against a physical board before routing again. Reconcile net names and rerun ERC, DRC and pad comparison. Keep one revision marking. Archive the actual assembly preview and final manufacturing files together.

- **J4, J5 and J6** are all 2×10 sockets at 2.54 mm pitch. J4 takes buttons, J5 mixes buttons and indicators, J6 carries turnout logic and ground. Use keyed connectors, clear pin 1 marks and a matching label on each cable. Preserve a drawing of both the mating face and the wire side.
- **J2a** mixes a raw input on pad 1, the 3.3 V rail on pads 2 and 3 and ground on pad 4. Separate supply input and accessory power. **J3b** has RL1 and RL2 only. Document the common return and the external driver interface.
- **J_BRK pad 1** is the only pad on IO19_SPARE. GPIO19 is USB D− on U3 pad 13. Omit the misleading breakout or route a genuinely available pin. **TP9–TP14** have no net. Remove them or connect them to measured signals. W11 on J1 is routed to GPIO14/21 but unused by the seven-turnout program.

### 2. Make the power path measurable

F1 and F2 are **zero-ohm links**. They provide no specified overcurrent protection. USB VBUS reaches VR1 through F1 and D1. J2a reaches it through F2 and D2. The net called +5V is downstream of a Schottky drop. VR1 pad 3 is the input, pad 2 and tab supply 3.3 V and pad 1 is ground. C5 is 22 µF at the input and C6 is 10 µF at the output. Check the fitted regulator against the [AMS1117 fixed SOT-223 pin diagram, p. 1, dropout table, p. 3 and stability notes, p. 4](https://robu-prod-media.s3.ap-south-1.amazonaws.com/uploads/2025/02/2404221546_Advanced-Monolithic-Systems-AMS1117-ADJ_C6188.pdf). Its exact supplier and capacitor characteristics are unresolved.

Measure the raw input, TP7 and TP5 under peak load and at cold start for each intended supply. Capture transients and regulator temperature. The narrowest reported tracks on VBUS_RAW, +5V and +3V3 are 0.4 mm. Validate the load before selecting protection and a regulator with enough headroom. [Espressif’s supply guidance](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html) calls for at least 500 mA at 3.3 V for the ESP design. Allow for the rest of the circuit separately.

**LED1–4** use the WS2812B-2020 footprint. Pin 4 of each is on 3.3 V. The [Worldsemi V1.0 sheet, pp. 2–4, pin table and typical application](https://www.mouser.com/pdfDocs/WS2812B-2020_V10_EN_181106150240761.pdf) does not qualify that supply. Confirm the exact installed variant. I would drop the RGB chain if the desk indicators suffice, or specify a part rated for the actual supply and logic levels. Check GPIO45 during reset. LED5 pad 1 goes to LED5_K via a 1 kΩ return to ground and pad 2 goes to 3.3 V. Verify the actual cathode and placement preview. The plugin found incomplete polarity evidence for LED5 and unresolved land markings for D1/D2.

### 3. Keep the outputs predictable

The turnout lines at J6 and the two relay signals at J3b are direct logic outputs. The board has no coil drivers on these nets. Check external input thresholds, current, common return and inactive levels while U3 resets. Verify current limiting for every external lamp. For a load that cannot tolerate continuous drive, require an independent pulse limit in its driver. The V2.3 boot path requests C after the blocking lamp test. It can pulse all seven turnouts. The browser does not model brownouts, mechanical motion or coil heating.

- **U3** matches the [Espressif WROOM-1 v1.8 pin table 3-1 and peripheral schematic, fig. 9-1, p. 41](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf). EN has a 10 kΩ pull-up and 1 µF to ground. USB D−/D+ go to pads 13/14. Both CC pins have separate 5.1 kΩ returns. Check ESD protection at the connector. Avoid module substitutions that reserve GPIO35–37 for octal memory. These pins carry L_C, L_D and T_D4.
- **U1/U2/U4** use the [TI PCF8575 SCPS121I pinout, fig. 4-1, p. 3 and typical application, §9.2, p. 18](https://www.ti.com/lit/ds/symlink/pcf8575.pdf). Their pads 22/23 carry SCL/SDA with 4.7 kΩ pull-ups. Address straps select 0x20/21/22. Verify rise times at 400 kHz and loads on the quasi-bidirectional ports.
- **Footprints** need a manual check. The land comparison flagged U3 and VR1 with incomplete or synthetic references. U3’s embedded pad 41 drills are 0.30 mm versus 0.20 mm in the comparison library. Confirm exposed-pad soldering and the manufacturer land drawings before changing anything. These warnings alone do not prove bad joints.

## Repeat the basic checks

Run the [software checks](../README.md#run-it-locally) from the repository root. For the historical ERC comparison, work in a temporary copy with the original basenames together. Expect errors. Do not synchronise or save the board from that schematic.

```sh
dir=$(mktemp -d)
cp hardware/CarrierBoardV2.kicad_* hardware/reference/CarrierBoardV2.kicad_sch "$dir/"
kicad-cli pcb drc --format json -o "$dir/drc.json" "$dir/CarrierBoardV2.kicad_pcb"
kicad-cli sch erc --format json -o "$dir/erc.json" "$dir/CarrierBoardV2.kicad_sch"
```
