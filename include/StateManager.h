// include/StateManager.h
#ifndef STATEMANAGER_H
#define STATEMANAGER_H

#include "SystemState.h"

// Forward declarations
class Weichensteuerung;
class Haltepunktsteuerung;

// Klasse zur Verwaltung der Systemzustände
class StateManager {
public:
    StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung);
    SystemState getCurrentState() const;
    void setState(SystemState newState);
    const char* getStateName() const;

private:
    SystemState currentState;
    Weichensteuerung& weichensteuerung;
    Haltepunktsteuerung& haltepunktsteuerung;

    void setFullState(SystemState newState);
};

#endif // STATEMANAGER_H
