#ifndef STATEMANAGER_H
#define STATEMANAGER_H

// Forward declarations
class Weichensteuerung;
class Haltepunktsteuerung;

// Enum für Systemzustände
enum class SystemState {
    STATE_C,    // Grundzustand
    STATE_D,    // Betriebszustand
    STATE_D1,   // Fahrstrasse 1
    STATE_D2,    // Fahrstrasse 2
    STATE_D3,    // Fahrstrasse 3
    STATE_D4    // Fahrstrasse 4
};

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