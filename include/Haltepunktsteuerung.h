#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// Forward declaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();
    void setHaltepunkte(SystemState state);
    uint16_t readExtender(uint8_t addr);
    void setHaltepunktLED(uint8_t pin, bool aktiv);

private:
    static bool haltepunkteZustaende[2][11];
};

#endif // HALTEPUNKTSTEUERUNG_H