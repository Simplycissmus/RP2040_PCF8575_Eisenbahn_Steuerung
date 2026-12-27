// include/StateManager.h
#ifndef STATEMANAGER_H
#define STATEMANAGER_H

#include "SystemState.h"

// Vorwärtsdeklarationen
class Weichensteuerung;
class Haltepunktsteuerung;

// Klasse zur Verwaltung der Systemzustände
class StateManager {
public:
    StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung);

    // Setzt den Zustand basierend auf dem gedrückten Button
    void setState(SystemState newState);

    // Methoden zur Verwaltung der Fahrstraße-Aktivierung
    void setFahrstrasseAktiv(bool aktiv);
    bool isFahrstrasseAktiv() const;

private:
    Weichensteuerung& weichensteuerung;
    Haltepunktsteuerung& haltepunktsteuerung;
    bool fahrstrasseAktiv; // Flag, ob eine Fahrstraße aktiviert wurde

    // Vollständige Status-Umsetzung bei Zustandwechsel oder Aktion
    void setFullState(SystemState newState);
};

#endif // STATEMANAGER_H
