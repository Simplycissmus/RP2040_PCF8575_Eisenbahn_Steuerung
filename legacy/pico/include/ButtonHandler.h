// include/ButtonHandler.h
#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

#include <Arduino.h>
#include "SystemState.h"
#include <Bounce2.h>          // Hinzugefügt für Debouncing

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

    // Bounce-Instanzen für Haupttasten
    Bounce bounceT_C;
    Bounce bounceT_D;
    Bounce bounceT_D1;
    Bounce bounceT_D2;
    Bounce bounceT_D3;
    Bounce bounceT_D4;

    // Initialisierungsfunktion für Bounce-Objekte
    void initializeBounces();
};

#endif // BUTTONHANDLER_H
