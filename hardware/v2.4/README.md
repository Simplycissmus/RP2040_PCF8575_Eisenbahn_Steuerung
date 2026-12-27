# CarrierBoard V2.4 · A little less board

**Unbuilt design study** · [Toggle the parts](https://simplycissmus.github.io/model-railway-controller/#study) · [Schematic PDF](CarrierBoardV24.pdf) · [KiCad project](CarrierBoardV24.kicad_pro) · [Checks and file hashes](validation.json)

[Rebuild guide and component choices](BUILD.md) · [Cable map for all 79 contacts](WIRING.md) · [Separate bench check](BUILD.md#bench-plan-after-design-review)

The first time I drew this board, I was trying to get rid of loose wires under my father’s control desk. Those cables now have a home. My rule for the redraw was simple. Leave them there.

[![The bottom edge opens under the ESP32-S3 antenna](../../webapp/carrier-v24-bare.png)](https://simplycissmus.github.io/model-railway-controller/#study)

Look just left of centre. The old layout had two traces inside the antenna clearance area. I moved them and cut a **22 × 7.25 mm opening** into the long edge. There is no carrier substrate across the mouth of that notch. The module still carries its own antenna. The opening has 1 mm inside radii, with a copper keepout on all six layers. Only about 0.1 mm nominal margin separates the start of the antenna area from the straight inner edge. Board tolerances, nearby wiring, mounting and radio performance remain untested.

![KiCad illustration of the same board with components](../../webapp/carrier-v24.png)

Some packages use generic models. The USB-C socket is missing from this rendering. The [PCB](CarrierBoardV24.kicad_pcb) and [schematic](CarrierBoardV24.kicad_sch) contain the connector.

> [!WARNING]
> My father’s railway still runs on [V2.3](../REVIEW.md). V2.4 has never been built or powered. **No fabrication or assembly approval.** The external driver stages and wiring are outside this project. Never connect track power, coils, motors or relay loads to these logic headers. There is no railway safety function.

## What the cables see

The comparison uses the archived [V2.3 PCB](../CarrierBoardV2.kicad_pcb). Its original schematic disagrees with the copper. I reconstructed the new schematic from the PCB and checked active signals against the firmware. The board keeps its 190 × 40 mm envelope and both M2 mounting holes. KiCad uses numeric references for a few old names.

| V2.3 label | V2.4 | Contacts | What stays connected |
| --- | --- | ---: | --- |
| J1 | J1 | 10 | W11 reserve pair, ground and mode indicators |
| J2a | J2 | 4 | 1 = 5 V input, 2 and 3 = 3.3 V output only, 4 = ground |
| J3b | J3 | 2 | 1 = RL1, 2 = RL2, logic only |
| J4 | J4 | 20 | Buttons for stops 10 down to 1 |
| J5 | J5 | 20 | Indicators, stop 11 buttons and mode keys |
| J6 | J6 | 20 | Six ground contacts, then seven pairs of turnout signals |

All 76 contacts retain their nets, footprints’ positions, orientation, pad geometry and drill sizes. This comparison cannot verify the fit of a real plug. J4, J5 and J6 look alike and are unkeyed. J3 and J4 have no ground pin. The desk needs a separate common return, for example via J2 pin 4.

**Outside those six headers** the auxiliary J_BRK becomes J7. Pin 1 is explicitly disconnected. Do not use the old IO19 marking. Pin 2 is 3.3 V out and pin 3 is ground. JP_BOOT becomes JP1. GPIO19 and GPIO20 serve USB. The shield now joins ground. Both USB data traces share In2 on the long parallel run. Crossings on neighbouring layers interrupt the ground reference. Impedance, stackup, ESD protection and signal quality remain open.

## Changes and limits

- **Module and I/O.** U3 targets [ESP32-S3-WROOM-1-N8](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf) with 8 MB flash and no PSRAM. Check GPIO35–37 before substituting a module. See Espressif’s [antenna and routing guidance](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html). The RGB chain on GPIO45 is gone. LED5 remains. C7 sits at EN, C8/C9 at the module supply, and C10–C12 sit behind the three [PCF8575DBR expanders](https://www.ti.com/lit/ds/symlink/pcf8575.pdf). Check clearance underneath the carrier.
- **Power.** Both inputs assume 5 V only. There is no USB PD negotiation. The unkeyed J2 puts 5 V next to 3.3 V. A shifted plug can destroy the logic. Feeding either 3.3 V output bypasses the input protection. The [AP7361C-33ER-13](https://www.diodes.com/datasheet/download/AP7361C.pdf) requires the ER pinout, with ground on 1, output on 2 and input on 3. No 3.3 V load budget has been established.
- **Protection limits.** F1 and F2 replace zero-ohm links with candidate [0805L075WR resettable fuses](https://www.littelfuse.com/assetdocs/littelfuse-ptc-0805l-datasheet?assetguid=3b1fa5dc-24aa-4363-b543-edb057c2fffa). The 0.75 A hold rating depends on temperature. It is no USB current limit. The trip characteristic may allow overload of the [SS14 diodes](https://www.vishay.com/en/product/88746/tab/quality/). D1 and D2 both put pad 1, the intended cathode, on VIN_OR. Verify actual package markings, protection coordination, copper thickness, voltage drop and regulator temperature. No overvoltage or reverse-input guarantee.
- **Startup.** W1–W7, W11 and RL1/RL2 lack hardware bias for a guaranteed inactive state. Check reset behaviour including RL2 on GPIO39. Firmware may pulse mode C twice during boot. External drivers must default to off and independently limit pulse duration where required. Keep loads disconnected during evaluation.
- **Lights.** J1 and J5 carry no 3.3 V supply. Provide suitable external drivers or individually current-limited active-low LED paths from 3.3 V within the verified sink budget. No direct lamps or 5 V pull-ups. The PCF8575 outputs are quasi-bidirectional.

## What was checked

| Check | Result on the published files |
| --- | --- |
| KiCad 10.0.8 | Zero ERC and DRC violations under the recorded settings, zero unrouted items and zero schematic parity issues |
| Independent net comparison | 250 of 250 pads agree, 22 intentionally unconnected entries ignored |
| Header regression | 76 of 76 contacts match V2.3, including position and net |
| Hardware plugin | 48 pin comparisons across 6 of 17 declared components, no pin errors and 11 warnings |
| Manufacturing preflight | **Failed**. Only 11 of 39 eligible footprints have manufacturer part numbers. D1/D2 polarity still lacks independent package evidence. Ratings, supply, thermal, current and ESD checks are incomplete. |

The [machine-readable record](validation.json) lists the ignored rules, including missing courtyards. Some plugin checks needed a separate KiCad runtime. A clean layout check cannot prove physical fit or electrical performance. Claude Code (Opus 5.6) reviewed the extracted design and returned **GO for an unbuilt portfolio study only**. I subsequently replaced ambiguous power labels next to J3 with RL1/RL2, numbered J2 and reran the checks.

Open the project with its local library tables and the supplied Rail24 libraries. To repeat the main checks from the repository root with KiCad 10 and Python 3, run

```sh
python3 test/layout.py
python3 test/v24.py
cd hardware/v2.4
kicad-cli sch erc --exit-code-violations -o /tmp/rail24-erc.rpt CarrierBoardV24.kicad_sch
kicad-cli pcb drc --refill-zones --schematic-parity --exit-code-violations -o /tmp/rail24-drc.rpt CarrierBoardV24.kicad_pcb
```

Original project work is under [MIT](../../LICENSE). Rail24 symbols were drawn for this project. Local footprints adapt the archived board and [KiCad library footprints](https://gitlab.com/kicad/libraries/kicad-footprints), with project-specific names, markings and geometry. KiCad library contributions retain [CC BY-SA 4.0 with the KiCad exception](https://www.kicad.org/libraries/license/). The illustrations use [KiCad 3D models](https://gitlab.com/kicad/libraries/kicad-packages3D).
