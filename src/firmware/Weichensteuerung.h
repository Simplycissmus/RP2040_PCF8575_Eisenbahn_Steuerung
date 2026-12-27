// src/firmware/Weichensteuerung.h
#ifndef FW_WEICHENSTEUERUNG_H
#define FW_WEICHENSTEUERUNG_H

#include "PinConfig.h"
#include "SystemState.h"
#include <Arduino.h>

struct WeicheStatus {
    bool schalten;
    bool abzweig;
    unsigned long startTime;
    bool aktiv;
    bool currentDirection;
};

class Weichensteuerung {
public:
    Weichensteuerung();

    void update();

    void setFahrstrasseD1();
    void setFahrstrasseD2();
    void setFahrstrasseD3();
    void setFahrstrasseD4();

    void setStateC();
    void setStateD();

    void getLastSwitchedPins(String& output) const;

    // Current commanded direction per weiche (1..7)
    bool getCurrentDirection(uint8_t weichenNr) const;

    // update() ends a pulse on the first loop tick after 1000 ms.
    void setWeiche(uint8_t weichenNr, bool abzweig);

private:
    WeicheStatus weichenStatus[7];

    static const int MAX_LOG_SIZE = 10;
    String switchedPinLog[MAX_LOG_SIZE];
    int logIndex;

    void logSwitchedPin(const char* pinName);
};

#endif
