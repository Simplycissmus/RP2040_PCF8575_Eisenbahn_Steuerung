#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

// Forward declarations
class StateManager;
class Haltepunktsteuerung;
enum class SystemState;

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