# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

RP2040-based model railway control system using PCF8575 I2C port expanders. Controls 7 track switches (Weichen), 11 stopping points (Haltepunkte), and implements a state machine for route management. Written in C++17 using Arduino framework.

## Build Commands

```bash
# Build
pio run

# Build and upload to RP2040
pio run -t upload

# Serial monitor (115200 baud)
pio device monitor

# Clean build
pio run -t clean
```

## Architecture

### Hardware Layer
- **RP2040** (Raspberry Pi Pico): 24 GPIO pins - 6 inputs (buttons), 2 outputs (status LEDs), 16 outputs (switch relays)
- **3x PCF8575** I2C expanders at 0x20, 0x21, 0x22: 22 inputs (stop point buttons) + 15 outputs (stop point LEDs + mode LEDs)
- I2C on GP4 (SDA) / GP5 (SCL)

### Signal Logic
- **Inputs**: Active LOW (pull-up, button shorts to GND)
- **LED Outputs**: Active LOW
- **Relay Outputs**: 1000ms HIGH pulse then LOW

### Core Classes

| Class | Purpose |
|-------|---------|
| `PinConfig` | Hardware abstraction - pin definitions, I2C expander communication |
| `StateManager` | Finite state machine (C, D, D1-D4 states), coordinates subsystems |
| `ButtonHandler` | Input debouncing via Bounce2 library (50ms interval) |
| `Weichensteuerung` | Switch control with pulse timing |
| `Haltepunktsteuerung` | Stop point LED management |

### State Machine

7 states: `STATE_C` (safe), `STATE_D` (operating), `STATE_D1-D4` (routes). Each state controls switch positions and stop point LED patterns.

### Pin Configuration

All pins defined in `PinConfig::pins[]` array with structure:
```cpp
struct Pin {
    uint8_t number;           // GPIO or expander bit
    DeviceType deviceType;    // RP2040 or EXTENDER
    uint8_t extenderAddress;  // I2C address (0x20-0x22)
    PinGroup group;           // Logical grouping
    bool isOutput;
    const char* name;         // Used for lookup
};
```

## Key Implementation Details

- **Debouncing**: Bounce2 library, 50ms interval, falling edge detection
- **Switch pulses**: 1000ms duration tracked via `millis()`
- **I2C**: Standard Wire library at 400kHz
- **Debug**: Serial output every 1 second with button/switch/state info

## Adding New Features

1. Define pins in `src/PinConfig.cpp` `pins[]` array
2. Add button detection in `ButtonHandler`
3. Add state handling in `StateManager::setFullState()`
4. Update `.doc/Technische Dokumentation.md` with new specifications

## Technical Documentation

Comprehensive hardware specs, state matrices, and architecture diagrams in `.doc/Technische Dokumentation.md` (German).
