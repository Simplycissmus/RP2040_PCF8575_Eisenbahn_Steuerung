#include "ButtonHandler.h"
#include "Haltepunktsteuerung.h"  // Vollständige Klassendefinition hinzugefügt
#include "StateManager.h"
#include "PinConfig.h"

ButtonHandler::ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung)
    : stateManager(stateManager), haltepunktsteuerung(haltepunktsteuerung) {}

SystemState ButtonHandler::handleButtons() {
    if (PinConfig::isButtonPressed("T_C")) {
        stateManager.setState(SystemState::STATE_C);
        return SystemState::STATE_C;
    }
    if (PinConfig::isButtonPressed("T_D")) {
        stateManager.setState(SystemState::STATE_D);
        return SystemState::STATE_D;
    }
    if (PinConfig::isButtonPressed("T_D1")) {
        stateManager.setState(SystemState::STATE_D1);
        return SystemState::STATE_D1;
    }
    if (PinConfig::isButtonPressed("T_D2")) {
        stateManager.setState(SystemState::STATE_D2);
        return SystemState::STATE_D2;
    }
    if (PinConfig::isButtonPressed("T_D3")) {
        stateManager.setState(SystemState::STATE_D3);
        return SystemState::STATE_D3;
    }
    if (PinConfig::isButtonPressed("T_D4")) {
        stateManager.setState(SystemState::STATE_D4);
        return SystemState::STATE_D4;
    }
    return stateManager.getCurrentState();
}

void ButtonHandler::handleHaltepunktButtons() {
    // Extender 1 (0x20) -> T_1A..T_11A
    uint16_t ext1_state = haltepunktsteuerung.readExtender(0x20);
    // Extender 2 (0x21) -> T_1B..T_11B
    uint16_t ext2_state = haltepunktsteuerung.readExtender(0x21);

    // Grüne Taster A => LED an
    for (int i = 0; i < 11; i++) {
        if (!(ext1_state & (1 << i))) {
            // T_iA gedrückt => grün an
            haltepunktsteuerung.setHaltepunktLED(i + 1, true);
        }
    }

    // Rote Taster B => grün aus
    for (int i = 0; i < 11; i++) {
        if (!(ext2_state & (1 << i))) {
            // T_iB gedrückt => grün aus
            haltepunktsteuerung.setHaltepunktLED(i + 1, false);
        }
    }
}