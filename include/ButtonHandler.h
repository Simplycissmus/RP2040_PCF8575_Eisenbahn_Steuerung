// include/ButtonHandler.h
#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

#include "PinConfig.h"
#include "StateManager.h"

// Forward declaration of Haltepunktsteuerung
class Haltepunktsteuerung;

class ButtonHandler {
public:
    ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung);
    SystemState handleButtons();
    void handleHaltepunktButtons();

private:
    StateManager& stateManager;
    Haltepunktsteuerung& haltepunktsteuerung;
};

#endif // BUTTONHANDLER_H