# V2.4 cable map

**Unbuilt.** [Read the limits first](BUILD.md). [Back to the study](README.md).

Look down on the component side with USB-C to the right and the antenna notch at the bottom. Each table follows the holes from top to bottom. On double sockets pin 1 is at the top right. J7 is turned around. A detached cable viewed from its wire side can be mirrored. Check continuity to the numbered pads with all power removed.

![Component-side orientation](../../webapp/carrier-v24-bare.png)

- **key** — active low, dry contact to common ground. Never inject a voltage.
- **light** — active low. Use a verified external indicator circuit with current limiting.
- **drive** — active high logic into an external fail-safe driver only.
- **reserve** — unused by the application. Leave open.
- **return** — shared logic ground. Wire the J4 return to J5 pad 2. Reference J3 receivers to J2 pad 4.

## J1 · Reserve and mode lights

| Left | Right |
| --- | --- |
| **2** `W11_STR` · reserve · U3 · GPIO21 | **1** `W11_UP` · reserve · U3 · GPIO14 |
| **4** `GND` · return | **3** `GND` · return |
| **6** `L_D4` · light · U4 · 0x22 · P16 | **5** `L_D3` · light · U4 · 0x22 · P15 |
| **8** `L_D2` · light · U4 · 0x22 · P14 | **7** `L_D1` · light · U4 · 0x22 · P13 |
| **10** `L_D` · light · U3 · GPIO36 | **9** `L_C` · light · U3 · GPIO35 |

## J2 · J2a · Power, socket omitted. Solder a fixed lead

| Single row |
| --- |
| **1** `J2A_RAW` · 5 V input only |
| **2** `+3V3` · output only |
| **3** `+3V3` · output only |
| **4** `GND` · return |

## J3 · J3b · Relay logic

| Single row |
| --- |
| **1** `RL1` · drive · U3 · GPIO38 |
| **2** `RL2` · drive · U3 · GPIO39 |

## J4 · Stop keys

| Left | Right |
| --- | --- |
| **2** `T_10B` · key · U2 · 0x21 · P11 | **1** `T_10A` · key · U1 · 0x20 · P11 |
| **4** `T_9B` · key · U2 · 0x21 · P10 | **3** `T_9A` · key · U1 · 0x20 · P10 |
| **6** `T_8B` · key · U2 · 0x21 · P07 | **5** `T_8A` · key · U1 · 0x20 · P07 |
| **8** `T_7B` · key · U2 · 0x21 · P06 | **7** `T_7A` · key · U1 · 0x20 · P06 |
| **10** `T_6B` · key · U2 · 0x21 · P05 | **9** `T_6A` · key · U1 · 0x20 · P05 |
| **12** `T_5B` · key · U2 · 0x21 · P04 | **11** `T_5A` · key · U1 · 0x20 · P04 |
| **14** `T_4B` · key · U2 · 0x21 · P03 | **13** `T_4A` · key · U1 · 0x20 · P03 |
| **16** `T_3B` · key · U2 · 0x21 · P02 | **15** `T_3A` · key · U1 · 0x20 · P02 |
| **18** `T_2B` · key · U2 · 0x21 · P01 | **17** `T_2A` · key · U1 · 0x20 · P01 |
| **20** `T_1B` · key · U2 · 0x21 · P00 | **19** `T_1A` · key · U1 · 0x20 · P00 |

## J5 · Stop lights and keys

| Left | Right |
| --- | --- |
| **2** `GND` · return | **1** `L_11A` · light · U4 · 0x22 · P12 |
| **4** `L_10A` · light · U4 · 0x22 · P11 | **3** `L_9A` · light · U4 · 0x22 · P10 |
| **6** `L_8A` · light · U4 · 0x22 · P07 | **5** `L_7A` · light · U4 · 0x22 · P06 |
| **8** `L_6A` · light · U4 · 0x22 · P05 | **7** `L_5A` · light · U4 · 0x22 · P04 |
| **10** `L_4A` · light · U4 · 0x22 · P03 | **9** `L_3A` · light · U4 · 0x22 · P02 |
| **12** `L_2A` · light · U4 · 0x22 · P01 | **11** `L_1A` · light · U4 · 0x22 · P00 |
| **14** `T_11B` · key · U2 · 0x21 · P12 | **13** `T_11A` · key · U1 · 0x20 · P12 |
| **16** `T_D4` · key · U3 · GPIO37 | **15** `T_D3` · key · U3 · GPIO48 |
| **18** `T_D2` · key · U3 · GPIO47 | **17** `T_D1` · key · U3 · GPIO42 |
| **20** `T_OP` · key · U3 · GPIO41 | **19** `T_C` · key · U3 · GPIO40 |

## J6 · Turnout logic

| Left | Right |
| --- | --- |
| **2** `GND` · return | **1** `GND` · return |
| **4** `GND` · return | **3** `GND` · return |
| **6** `GND` · return | **5** `GND` · return |
| **8** `W7_STR` · drive · U3 · GPIO13 | **7** `W7_UP` · drive · U3 · GPIO12 |
| **10** `W6_STR` · drive · U3 · GPIO11 | **9** `W6_UP` · drive · U3 · GPIO10 |
| **12** `W5_STR` · drive · U3 · GPIO18 | **11** `W5_UP` · drive · U3 · GPIO17 |
| **14** `W4_STR` · drive · U3 · GPIO16 | **13** `W4_UP` · drive · U3 · GPIO15 |
| **16** `W3_STR` · drive · U3 · GPIO7 | **15** `W3_UP` · drive · U3 · GPIO6 |
| **18** `W2_STR` · drive · U3 · GPIO5 | **17** `W2_UP` · drive · U3 · GPIO4 |
| **20** `W1_STR` · drive · U3 · GPIO2 | **19** `W1_UP` · drive · U3 · GPIO1 |

## J7 · J_BRK · Auxiliary

| Single row |
| --- |
| **3** `GND` · return |
| **2** `+3V3` · output only |
| **1** `NC` · leave open |
