// src/firmware/Haltepunktsteuerung.cpp
//
// Logic identical to V1 — same pattern table for STATE_C / STATE_D, same
// active-LOW LED semantics on PCF 0x22. Routed through PinConfig::setLED()
// so the V1 raw Wire writes that bypassed the shadow are no longer needed.

#include "Haltepunktsteuerung.h"
#include "SystemState.h"
#include <Wire.h>
#include <Arduino.h>

bool Haltepunktsteuerung::haltepunkteZustaende[2][11] = {
    // STATE_C — L_1A..L_11A on/off pattern
    { true,  false, false, false, false, true,  true,  false, false, false, true },
    // STATE_D — L_1A..L_11A on/off pattern
    { false, true,  false, false, false, true,  false, false, false, false, true }
};

Haltepunktsteuerung::Haltepunktsteuerung() {}

void Haltepunktsteuerung::setHaltepunkte(SystemState state) {
    int idx = (state == SystemState::STATE_C) ? 0 : 1;
    for (int i = 0; i < 11; i++) {
        setHaltepunktLED(i + 1, haltepunkteZustaende[idx][i]);
    }
}

void Haltepunktsteuerung::setHaltepunktLED(uint8_t pin, bool aktiv) {
    // pin is 1..11 — same numbering as V1 (matches L_xA on PCF 0x22 bits 0..10).
    String name = "L_" + String(pin) + "A";
    PinConfig::setLED(name.c_str(), aktiv);
}

uint16_t Haltepunktsteuerung::readExtender(uint8_t addr) {
    return PinConfig::readExpander(addr);
}

String Haltepunktsteuerung::getHaltepunktStatus() const {
    // Commands only. The panel has no physical feedback from the stops.
    const auto shadow = PinConfig::getExpanderOutputShadow(0x22);
    String status = "Stop LEDs commanded (1-11): ";
    for (int i = 0; i < 11; ++i) status += (shadow & (1u << i)) ? '0' : '1';
    return status;
}
