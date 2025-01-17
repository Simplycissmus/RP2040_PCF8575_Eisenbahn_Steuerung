// include/Weichensteuerung.h
#ifndef WEICHENSTEUERUNG_H
#define WEICHENSTEUERUNG_H

#include "PinConfig.h"
#include "SystemState.h"
#include <Arduino.h>

// Struktur zur Verfolgung des Weichenzustands
struct WeicheStatus {
    bool schalten;           // Ob die Weiche geschaltet werden soll
    bool abzweig;            // Richtung der Weiche (true = Abzweig, false = Geradeaus)
    unsigned long startTime; // Startzeit des Schaltimpulses
    bool aktiv;              // Ob die Weiche gerade geschaltet wird
    bool currentDirection;   // Aktuelle Richtung der Weiche: true = Abzweig, false = Geradeaus
};

class Weichensteuerung {
public:
    Weichensteuerung();

    // Muss regelmäßig im Hauptloop aufgerufen werden
    void update();

    // Methoden zur Fahrstraße
    void setFahrstrasseD1();
    void setFahrstrasseD2();
    void setFahrstrasseD3();
    void setFahrstrasseD4();

    // Methoden zur Handhabung von Button C und D
    void setStateC();
    void setStateD();

    // Protokolliert die letzten geschalteten Pins
    void getLastSwitchedPins(String& output) const;

private:
    void setWeiche(uint8_t weichenNr, bool abzweig);
    void setFahrstrasse(SystemState fahrstrasse);

    // Neue Methode zur bedingten Weichensetzung
    void setWeicheIfNeeded(uint8_t weichenNr, bool desiredAbzweig);

    // Array zur Verfolgung des Status der Weichen (1 bis 7)
    WeicheStatus weichenStatus[7];

    // Log der letzten geschalteten Pins
    static const int MAX_LOG_SIZE = 10;
    String switchedPinLog[MAX_LOG_SIZE];
    int logIndex;

    void logSwitchedPin(const char* pinName);
};

#endif // WEICHENSTEUERUNG_H
