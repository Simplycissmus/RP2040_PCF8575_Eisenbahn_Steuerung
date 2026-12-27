// src/firmware/StateManager.h
#ifndef FW_STATEMANAGER_H
#define FW_STATEMANAGER_H

#include "SystemState.h"

class Weichensteuerung;
class Haltepunktsteuerung;

class StateManager {
public:
    StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung);

    void setState(SystemState newState);

    void setFahrstrasseAktiv(bool aktiv);
    bool isFahrstrasseAktiv() const;

    SystemState getCurrentState() const { return currentState; }

private:
    Weichensteuerung& weichensteuerung;
    Haltepunktsteuerung& haltepunktsteuerung;
    bool fahrstrasseAktiv;
    SystemState currentState;

    void setFullState(SystemState newState);
};

#endif
