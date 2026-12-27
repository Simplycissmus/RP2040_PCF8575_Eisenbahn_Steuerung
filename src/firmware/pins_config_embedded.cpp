// CarrierBoard V2.3 ROM pin map. See test/layout.py for the copper comparison.
#include <pgmspace.h>
extern const char PINS_CONFIG_JSON[] PROGMEM;
const char PINS_CONFIG_JSON[] PROGMEM = R"PINSJSON(
{
  "version": 1,
  "meta": {
    "board": "CarrierBoardV2.3",
    "mcu": "ESP32-S3",
    "updated": "2026-05-12"
  },
  "timing": {
    "debounceMs": 50,
    "switchPulseMs": 1000,
    "i2cFrequencyHz": 400000
  },
  "devices": {
    "mcu": {
      "type": "esp32s3",
      "name": "U3"
    },
    "expanders": [
      {
        "id": "U1",
        "type": "PCF8575",
        "address": "0x20",
        "purpose": "HP Taster A (Ein)"
      },
      {
        "id": "U2",
        "type": "PCF8575",
        "address": "0x21",
        "purpose": "HP Taster B (Aus)"
      },
      {
        "id": "U4",
        "type": "PCF8575",
        "address": "0x22",
        "purpose": "HP + Mode LEDs"
      }
    ]
  },
  "signals": [
    {
      "name": "T_C",
      "direction": "input",
      "activeLow": true,
      "group": "OPERATING_MODE",
      "pin": {
        "device": "mcu",
        "gpio": 40
      },
      "description": "Taster Grundzustand"
    },
    {
      "name": "T_OP",
      "direction": "input",
      "activeLow": true,
      "group": "OPERATING_MODE",
      "pin": {
        "device": "mcu",
        "gpio": 41
      },
      "description": "Taster Betriebszustand"
    },
    {
      "name": "T_D1",
      "direction": "input",
      "activeLow": true,
      "group": "OPERATING_MODE",
      "pin": {
        "device": "mcu",
        "gpio": 42
      },
      "description": "Taster Fahrstrasse D1"
    },
    {
      "name": "T_D2",
      "direction": "input",
      "activeLow": true,
      "group": "OPERATING_MODE",
      "pin": {
        "device": "mcu",
        "gpio": 47
      },
      "description": "Taster Fahrstrasse D2"
    },
    {
      "name": "T_D3",
      "direction": "input",
      "activeLow": true,
      "group": "OPERATING_MODE",
      "pin": {
        "device": "mcu",
        "gpio": 48
      },
      "description": "Taster Fahrstrasse D3"
    },
    {
      "name": "T_D4",
      "direction": "input",
      "activeLow": true,
      "group": "OPERATING_MODE",
      "pin": {
        "device": "mcu",
        "gpio": 37
      },
      "description": "Taster Fahrstrasse D4"
    },
    {
      "name": "L_C",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "mcu",
        "gpio": 35
      },
      "description": "LED Grundzustand"
    },
    {
      "name": "L_D",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "mcu",
        "gpio": 36
      },
      "description": "LED Betriebszustand"
    },
    {
      "name": "RL1",
      "direction": "output",
      "activeLow": false,
      "group": "MAIN_CONTROL",
      "pin": {
        "device": "mcu",
        "gpio": 38
      },
      "description": "Relais Fahrspannungsumschaltung"
    },
    {
      "name": "RL2",
      "direction": "output",
      "activeLow": false,
      "group": "MAIN_CONTROL",
      "pin": {
        "device": "mcu",
        "gpio": 39
      },
      "description": "Relais Richtungsumschaltung"
    },
    {
      "name": "R_W1↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 1
      },
      "description": "Relais Weiche 1 Abzweig"
    },
    {
      "name": "R_W1→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 2
      },
      "description": "Relais Weiche 1 Geradeaus"
    },
    {
      "name": "R_W2↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 4
      },
      "description": "Relais Weiche 2 Abzweig"
    },
    {
      "name": "R_W2→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 5
      },
      "description": "Relais Weiche 2 Geradeaus"
    },
    {
      "name": "R_W3↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 6
      },
      "description": "Relais Weiche 3 Abzweig"
    },
    {
      "name": "R_W3→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 7
      },
      "description": "Relais Weiche 3 Geradeaus"
    },
    {
      "name": "R_W4↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 15
      },
      "description": "Relais Weiche 4 Abzweig"
    },
    {
      "name": "R_W4→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 16
      },
      "description": "Relais Weiche 4 Geradeaus"
    },
    {
      "name": "R_W5↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 17
      },
      "description": "Relais Weiche 5 Abzweig"
    },
    {
      "name": "R_W5→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 18
      },
      "description": "Relais Weiche 5 Geradeaus"
    },
    {
      "name": "R_W6↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 10
      },
      "description": "Relais Weiche 6 Abzweig"
    },
    {
      "name": "R_W6→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 11
      },
      "description": "Relais Weiche 6 Geradeaus"
    },
    {
      "name": "R_W7↑",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 12
      },
      "description": "Relais Weiche 7 Abzweig"
    },
    {
      "name": "R_W7→",
      "direction": "output",
      "activeLow": false,
      "group": "SWITCHES",
      "pulseMs": 1000,
      "pin": {
        "device": "mcu",
        "gpio": 13
      },
      "description": "Relais Weiche 7 Geradeaus"
    },
    {
      "name": "T_1A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 0
      },
      "description": "Taster Haltepunkt 1 Ein"
    },
    {
      "name": "T_2A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 1
      },
      "description": "Taster Haltepunkt 2 Ein"
    },
    {
      "name": "T_3A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 2
      },
      "description": "Taster Haltepunkt 3 Ein"
    },
    {
      "name": "T_4A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 3
      },
      "description": "Taster Haltepunkt 4 Ein"
    },
    {
      "name": "T_5A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 4
      },
      "description": "Taster Haltepunkt 5 Ein"
    },
    {
      "name": "T_6A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 5
      },
      "description": "Taster Haltepunkt 6 Ein"
    },
    {
      "name": "T_7A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 6
      },
      "description": "Taster Haltepunkt 7 Ein"
    },
    {
      "name": "T_8A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 7
      },
      "description": "Taster Haltepunkt 8 Ein"
    },
    {
      "name": "T_9A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 8
      },
      "description": "Taster Haltepunkt 9 Ein"
    },
    {
      "name": "T_10A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 9
      },
      "description": "Taster Haltepunkt 10 Ein"
    },
    {
      "name": "T_11A",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U1",
        "bit": 10
      },
      "description": "Taster Haltepunkt 11 Ein"
    },
    {
      "name": "T_1B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 0
      },
      "description": "Taster Haltepunkt 1 Aus"
    },
    {
      "name": "T_2B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 1
      },
      "description": "Taster Haltepunkt 2 Aus"
    },
    {
      "name": "T_3B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 2
      },
      "description": "Taster Haltepunkt 3 Aus"
    },
    {
      "name": "T_4B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 3
      },
      "description": "Taster Haltepunkt 4 Aus"
    },
    {
      "name": "T_5B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 4
      },
      "description": "Taster Haltepunkt 5 Aus"
    },
    {
      "name": "T_6B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 5
      },
      "description": "Taster Haltepunkt 6 Aus"
    },
    {
      "name": "T_7B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 6
      },
      "description": "Taster Haltepunkt 7 Aus"
    },
    {
      "name": "T_8B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 7
      },
      "description": "Taster Haltepunkt 8 Aus"
    },
    {
      "name": "T_9B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 8
      },
      "description": "Taster Haltepunkt 9 Aus"
    },
    {
      "name": "T_10B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 9
      },
      "description": "Taster Haltepunkt 10 Aus"
    },
    {
      "name": "T_11B",
      "direction": "input",
      "activeLow": true,
      "group": "STOP_POINTS",
      "pin": {
        "device": "U2",
        "bit": 10
      },
      "description": "Taster Haltepunkt 11 Aus"
    },
    {
      "name": "L_1A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 0
      },
      "description": "LED Haltepunkt 1"
    },
    {
      "name": "L_2A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 1
      },
      "description": "LED Haltepunkt 2"
    },
    {
      "name": "L_3A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 2
      },
      "description": "LED Haltepunkt 3"
    },
    {
      "name": "L_4A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 3
      },
      "description": "LED Haltepunkt 4"
    },
    {
      "name": "L_5A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 4
      },
      "description": "LED Haltepunkt 5"
    },
    {
      "name": "L_6A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 5
      },
      "description": "LED Haltepunkt 6"
    },
    {
      "name": "L_7A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 6
      },
      "description": "LED Haltepunkt 7"
    },
    {
      "name": "L_8A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 7
      },
      "description": "LED Haltepunkt 8"
    },
    {
      "name": "L_9A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 8
      },
      "description": "LED Haltepunkt 9"
    },
    {
      "name": "L_10A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 9
      },
      "description": "LED Haltepunkt 10"
    },
    {
      "name": "L_11A",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 10
      },
      "description": "LED Haltepunkt 11"
    },
    {
      "name": "L_D1",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 11
      },
      "description": "LED Fahrstrasse D1"
    },
    {
      "name": "L_D2",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 12
      },
      "description": "LED Fahrstrasse D2"
    },
    {
      "name": "L_D3",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 13
      },
      "description": "LED Fahrstrasse D3"
    },
    {
      "name": "L_D4",
      "direction": "output",
      "activeLow": true,
      "group": "STATUS_LEDS",
      "pin": {
        "device": "U4",
        "bit": 14
      },
      "description": "LED Fahrstrasse D4"
    }
  ]
}
)PINSJSON";
