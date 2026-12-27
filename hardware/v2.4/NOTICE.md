# Library and source notices

The original board design, Rail24 schematic symbols, firmware, tests and documentation are covered by the [project MIT licence](../../LICENSE). Third-party works retain their respective terms.

The local **Rail24.pretty** footprint library is derived from the [installed board](../CarrierBoardV2.kicad_pcb) and [KiCad footprint libraries](https://gitlab.com/kicad/libraries/kicad-footprints) by the KiCad library contributors. The local derivatives retain [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) with the [KiCad library exception](https://www.kicad.org/libraries/license/). The exception permits using the library in board designs without requiring the resulting design to carry the library licence.

- Legacy sources include the ESP module, PCF, regulator, diode, USB, button, terminal strips, passives, jumper, test points and mounting holes in the archived KiCad layout.
- The additional resistor, capacitor and transistor-outline packages use KiCad Resistor_SMD, Capacitor_SMD and Package_TO_SOT_SMD geometry. The fuse uses a customised 0805 land pattern. Changes include local names, text, courtyard or mask details, antenna clearance, orientation, layer and marking adjustments.
- The illustrations use [KiCad 3D models](https://gitlab.com/kicad/libraries/kicad-packages3D) under the same library terms. These are illustrative component envelopes. The 3D library itself is not included.

The PlatformIO build resolves Arduino, Bounce2, ArduinoJson and, for the earlier target, Adafruit NeoPixel independently. Their licences remain in effect. This source distribution includes no prebuilt firmware.
