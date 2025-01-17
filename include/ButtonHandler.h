// include/ButtonHandler.h
#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

#include <Arduino.h>          // Hinzugefügt, um den Typ String zu erkennen
#include "SystemState.h"

// Vorwärtsdeklarationen
class StateManager;
class Haltepunktsteuerung;

class ButtonHandler {
public:
    ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung);

    // Verarbeitet gedrückte Haupttasten und gibt den entsprechenden Zustand zurück
    SystemState handleMainButtons();

    // Verarbeitet die Haltepunkt-Taster (T_1A–T_11B)
    void handleHaltepunktButtons();

    // Gibt den zuletzt gedrückten Button zurück
    const char* getLastButtonPressed() const;

private:
    StateManager& stateManager;
    Haltepunktsteuerung& haltepunktsteuerung;
    String lastButtonPressed; // Ändert von const char* zu String
};

#endif // BUTTONHANDLER_H
