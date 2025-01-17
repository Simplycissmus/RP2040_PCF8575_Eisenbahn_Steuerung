// include/Weichensteuerung.h
#ifndef WEICHENSTEUERUNG_H
#define WEICHENSTEUERUNG_H

#include "PinConfig.h"
#include "SystemState.h"
#include <Arduino.h>

// Vorwärtsdeklaration
enum class SystemState;

// Struktur zur Verfolgung des Weichenzustands
struct WeicheStatus {
    bool schalten;           // Ob die Weiche geschaltet werden soll
    bool abzweig;            // Richtung der Weiche
    unsigned long startTime; // Startzeit des Schaltimpulses
    bool aktiv;              // Ob die Weiche gerade geschaltet wird
};

class Weichensteuerung {
public:
    Weichensteuerung();
    void update(); // Muss regelmäßig im Hauptloop aufgerufen werden

    void setFahrstrasseD1();
    void setFahrstrasseD2();
    void setFahrstrasseD3();
    void setFahrstrasseD4();

private:
    void setWeiche(uint8_t weichenNr, bool abzweig);
    void setFahrstrasse(SystemState fahrstrasse);

    // Array zur Verfolgung des Status der Weichen (1 bis 7)
    WeicheStatus weichenStatus[7];
};

#endif // WEICHENSTEUERUNG_H
