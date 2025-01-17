// src/ButtonHandler.cpp

#include "ButtonHandler.h"
#include "PinConfig.h"
#include "StateManager.h"
#include "Haltepunktsteuerung.h"
#include <Arduino.h> // Für Serial-Ausgaben

ButtonHandler::ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung)
    : stateManager(stateManager), haltepunktsteuerung(haltepunktsteuerung), lastButtonPressed("None") {}

SystemState ButtonHandler::handleButtons() {
    bool actionTaken = false;

    if (PinConfig::isButtonPressed("T_C")) {
        lastButtonPressed = "T_C";
        actionTaken = true;
        return SystemState::STATE_C;
    }
    if (PinConfig::isButtonPressed("T_D")) {
        lastButtonPressed = "T_D";
        actionTaken = true;
        return SystemState::STATE_D;
    }
    if (PinConfig::isButtonPressed("T_D1")) {
        lastButtonPressed = "T_D1";
        actionTaken = true;
        return SystemState::STATE_D1;
    }
    if (PinConfig::isButtonPressed("T_D2")) {
        lastButtonPressed = "T_D2";
        actionTaken = true;
        return SystemState::STATE_D2;
    }
    if (PinConfig::isButtonPressed("T_D3")) {
        lastButtonPressed = "T_D3";
        actionTaken = true;
        return SystemState::STATE_D3;
    }
    if (PinConfig::isButtonPressed("T_D4")) {
        lastButtonPressed = "T_D4";
        actionTaken = true;
        return SystemState::STATE_D4;
    }

    if (!actionTaken) {
        return SystemState::STATE_UNKNOWN; // Keine Aktion erforderlich
    }

    return SystemState::STATE_UNKNOWN; // Fallback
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

const char* ButtonHandler::getLastButtonPressed() const {
    return lastButtonPressed;
}
