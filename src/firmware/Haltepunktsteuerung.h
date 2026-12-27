// src/firmware/Haltepunktsteuerung.h
#ifndef FW_HALTEPUNKTSTEUERUNG_H
#define FW_HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    void setHaltepunkte(SystemState state);

    // Live read of an expander's input port (used by ButtonHandler).
    uint16_t readExtender(uint8_t addr);

    // Set a single HP-LED (1..11) — bits 0..10 on PCF 0x22.
    void setHaltepunktLED(uint8_t pin, bool aktiv);

    String getHaltepunktStatus() const;

private:
    static bool haltepunkteZustaende[2][11];
};

#endif
