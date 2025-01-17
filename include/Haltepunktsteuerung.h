// include/Haltepunktsteuerung.h
#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// Vorwärtsdeklaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    void setHaltepunkte(SystemState state); // Deklaration der neuen Funktion
    void processHaltepunkte();

private:
    void setHaltepunktLED(uint8_t pin, bool aktiv);
    static bool haltepunkteZustaende[2][11]; // Deklaration des Arrays als static member
};

#endif // HALTEPUNKTSTEUERUNG_H