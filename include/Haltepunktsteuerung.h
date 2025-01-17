// include/Haltepunktsteuerung.h
#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// Forward declaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    // Setzt die Haltepunkte basierend auf dem Zustand
    void setHaltepunkte(SystemState state);

    // Liest den Zustand eines Expanders
    uint16_t readExtender(uint8_t addr);

    // Setzt eine Haltepunkt-LED (active LOW)
    void setHaltepunktLED(uint8_t pin, bool aktiv);

private:
    static bool haltepunkteZustaende[2][11];
};

#endif // HALTEPUNKTSTEUERUNG_H
