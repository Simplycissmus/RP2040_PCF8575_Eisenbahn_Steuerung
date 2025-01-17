// include/ButtonHandler.h
#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

#include "SystemState.h"

// Vorwärtsdeklarationen
class StateManager;
class Haltepunktsteuerung;

class ButtonHandler {
public:
    ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung);

    // Verarbeitet gedrückte Tasten und gibt den entsprechenden Zustand zurück
    SystemState handleButtons();

    // Verarbeitet die Haltepunkte (T_1A–T_11A, T_1B–T_11B)
    void handleHaltepunktButtons();

    // Gibt den zuletzt gedrückten Button zurück
    const char* getLastButtonPressed() const;

private:
    StateManager& stateManager;
    Haltepunktsteuerung& haltepunktsteuerung;
    const char* lastButtonPressed;
};

#endif // BUTTONHANDLER_H
