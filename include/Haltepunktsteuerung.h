// include/Haltepunktsteuerung.h
#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// Vorwärtsdeklaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    void setHaltepunkte(SystemState state); // Setzt die Haltepunkte basierend auf dem Zustand
    void processHaltepunkte();             // Verarbeitet die Tastereingaben für Haltepunkte

private:
    void setHaltepunktLED(uint8_t pin, bool aktiv); // Setzt eine einzelne Haltepunkt-LED
    uint16_t readExtender(uint8_t addr);            // Liest den Zustand eines Extenders

    static bool haltepunkteZustaende[2][11]; // Zustand der Haltepunkte für STATE_C und STATE_D
};

#endif // HALTEPUNKTSTEUERUNG_H
