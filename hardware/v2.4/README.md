# CarrierBoard V2.4 · A little less board

**RC1 · unbuilt logic prototype** · [Engineering review](ENGINEERING.md) · [Toggle the parts](https://simplycissmus.github.io/model-railway-controller/#study) · [Schematic PDF](CarrierBoardV24.pdf) · [KiCad project](CarrierBoardV24.kicad_pro) · [Checks and file hashes](validation.json)

[Rebuild guide and component choices](BUILD.md) · [Cable map for all 79 contacts](WIRING.md) · [Separate bench check](BUILD.md#bench-plan-after-design-review)

The first time I drew this board, I was trying to get rid of loose wires under my father’s control desk. Those cables now have a home. My rule for the redraw was simple. Leave them there.

[![The bottom edge opens under the ESP32-S3 antenna](../../webapp/carrier-v24-bare.png)](https://simplycissmus.github.io/model-railway-controller/#study)

Look just left of centre. The old layout had two traces inside the antenna clearance area. I moved them and cut a **22 × 7.55 mm opening** into the long edge. There is no carrier substrate across the mouth of that notch. The module still carries its own antenna. The opening has 1 mm inside radii, with a copper keepout on all six layers. About 0.4 mm nominal margin separates the start of the antenna area from the straight inner edge. Board tolerances, nearby wiring, mounting and radio performance remain untested.

![KiCad illustration of the same board with components](../../webapp/carrier-v24.png)

Some packages use generic models. The USB-C socket is missing from this rendering. The [PCB](CarrierBoardV24.kicad_pcb) and [schematic](CarrierBoardV24.kicad_sch) contain the connector.

> [!WARNING]
> My father’s railway still runs on [V2.3](../REVIEW.md). V2.4 has never been built or powered. **No fabrication or assembly approval.** One isolated, current-limited 5 V SELV source only, connect with power off. No hot plugging. The V2.3 firmware target can energise all seven turnout outputs on boot. The external driver stages and wiring are outside this project. Never connect track power, coils, motors or relay loads to these logic headers. There is no railway safety function.

## What the cables see

The comparison uses the archived [V2.3 PCB](../CarrierBoardV2.kicad_pcb). Its original schematic disagrees with the copper. I reconstructed the new schematic from the PCB and checked active signals against the firmware. The board keeps its 190 × 40 mm envelope and both original M2 mounting holes and adds a third at the connector end. KiCad uses numeric references for a few old names.

| V2.3 label | V2.4 | Contacts | What stays connected |
| --- | --- | ---: | --- |
| J1 | J1 | 10 | W11 reserve pair, ground and mode indicators |
| J2a | J2 | 4 | Socket omitted. Captive lead, 1 = 5 V input, 2 and 3 = 3.3 V output only, 4 = ground |
| J3b | J3 | 2 | 1 = RL1, 2 = RL2, logic only |
| J4 | J4 | 20 | Buttons for stops 10 down to 1 |
| J5 | J5 | 20 | Indicators, stop 11 buttons and mode keys |
| J6 | J6 | 20 | Six ground contacts, then seven pairs of turnout signals |

All 76 cable pads retain their nets, footprints’ positions, orientation, pad geometry and drill sizes. This comparison cannot verify the fit of a real plug. J4, J5 and J6 look alike and are unkeyed. J3 and J4 have no ground pin. Route the key return separately to J5 pin 2 and reference the relay receivers to J2 pin 4.

**J2 is intentionally vacant.** Solder the fixed power lead described in the [build guide](BUILD.md). Reusing the original socket can put 5 V on the logic rail if a plug is shifted. The auxiliary J_BRK becomes J7. Leave pin 1 open, pin 2 is 3.3 V out and pin 3 is ground. GPIO19 and GPIO20 serve USB. JP_BOOT becomes JP1.

## What changed after the first study

- **ESP32-S3-WROOM-1-N16R2.** Twice the flash and 2 MB of Quad PSRAM. An Octal PSRAM variant would take over the three pins used by the C and D lights and the D4 key.
- **USB.** A slew-controlled input switch, data-line protection and two series resistors. The inner pair now runs between ground pours. The [impedance estimate](ENGINEERING.md#routing-and-mechanics) depends on the final stackup.
- **Startup.** Pull-downs on all 18 active-high lines, a boot button, UART pads and a [dedicated firmware target](../../platformio.ini). The new application waits for a fresh command. The separate [bench check](../../bench/v24/) cannot request a route.
- **Support and service.** A third M2 hole supports the left end and the boot button avoids soldering JP1. Leave room for components on the underside.

![Back of the V2.4 prototype showing the output pull-downs](../../webapp/carrier-v24-back.png)

## What was checked

| Check | Result on the published files |
| --- | --- |
| KiCad 10.0.8 | Zero ERC and DRC violations under the recorded settings, zero unrouted items and zero schematic parity issues |
| Independent net comparison | 310 of 310 pads agree. 22 unconnected entries ignored |
| Interface comparison | 76 of 76 original cable pads match, including position and net. The guide covers J7 as well |
| Parts | All 62 fitted parts and the optional J2 have manufacturer numbers. The audit counts JP1 as a 64th position |
| Catalog pin mapping | 64 comparisons on 11 of 19 declared components. Zero errors, eight warnings |
| Manufacturing review | **Open.** The aggregate runtime lacked native KiCad support. Native checks ran separately. 17 orientation checks await placement or manual review |

[Validation record and hashes](validation.json) · [Open checks before manufacturing](BUILD.md#what-still-blocks-fabrication) · [Library notices](NOTICE.md)

Claude Code (Opus 5.6) independently reviewed extracted PCB data, the schematic netlist, selected firmware and test results. It found no remaining schematic blocker for evaluating the **unloaded logic prototype** under the [specified conditions](ENGINEERING.md). It accepted publication as untested. The reviewer did not examine a fabricator preview or a physical unit. Manufacturer package checks, diode orientation, stackup, capacitor derating, thermal measurements and external-driver proof remain open. The documented KiCad settings skip some checks including missing courtyards. The external footprint-drift check skipped the custom library, so its pass status provides no independent package evidence. Capacitor voltage ratings could not be inferred for any of the 14 parts. The ampacity tool used a generic copper weight. Do not apply its output to the 0.5 oz inner layers.

Open the project with its local library tables and the supplied Rail24 libraries. To repeat the main checks from the repository root with KiCad 10 and Python 3, run

```sh
python3 test/rebuild_guide.py
python3 test/usb_reference.py
cd hardware/v2.4
kicad-cli sch erc --exit-code-violations -o /tmp/rail24-erc.rpt CarrierBoardV24.kicad_sch
kicad-cli pcb drc --refill-zones --schematic-parity --exit-code-violations -o /tmp/rail24-drc.rpt CarrierBoardV24.kicad_pcb
```

Original project work is under [MIT](../../LICENSE). Rail24 symbols were drawn for this project. Local footprints adapt the archived board and [KiCad library footprints](https://gitlab.com/kicad/libraries/kicad-footprints), with project-specific names, markings and geometry. KiCad library contributions retain [CC BY-SA 4.0 with the KiCad exception](https://www.kicad.org/libraries/license/). The illustrations use [KiCad 3D models](https://gitlab.com/kicad/libraries/kicad-packages3D).
