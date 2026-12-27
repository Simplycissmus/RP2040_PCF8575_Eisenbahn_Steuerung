// src/firmware/ButtonHandler.h
#ifndef FW_BUTTONHANDLER_H
#define FW_BUTTONHANDLER_H

#include <Arduino.h>
#include "SystemState.h"
#include <Bounce2.h>

class StateManager;
class Haltepunktsteuerung;

class ButtonHandler {
public:
    ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung);

    // Bounce2 attach() calls pinMode() under the hood, which on ESP32 must
    // not run before setup() (the GPIO HAL isn't ready yet). Call this once
    // from setup() after PinConfig::initializePins().
    void begin();

    // Returns the new state if a main button just had a falling edge,
    // STATE_UNKNOWN otherwise. Does not call setState() itself — that
    // happens in main loop.
    SystemState handleMainButtons();

    unsigned pressedModeKeys();
    void handleHaltepunktButtons();

    const char* getLastButtonPressed() const;

    // Inject a "virtual press" from the web UI. Has the same observable
    // effect as a physical button: returns the corresponding SystemState
    // (or UNKNOWN if name is invalid).
    SystemState simulateMainButton(const char* name);

private:
    StateManager& stateManager;
    Haltepunktsteuerung& haltepunktsteuerung;
    String lastButtonPressed;

    Bounce bounceT_C;
    Bounce bounceT_D;
    Bounce bounceT_D1;
    Bounce bounceT_D2;
    Bounce bounceT_D3;
    Bounce bounceT_D4;

    // HP-Taster Falling-Edge-Detection: vorheriger PCF-input-Snapshot
    // damit handleHaltepunktButtons() nur auf 1→0-Transitions reagiert,
    // nicht auf den Daueranliegenden-gedrückt-Zustand UND nicht auf
    // I²C-Glitches die einzelne Bits als "gedrückt" fehlinterpretieren.
    // 0xFFFF = nichts gedrückt (Pull-up state).
    uint16_t prevExt1 = 0xFFFF;
    uint16_t prevExt2 = 0xFFFF;

    void initializeBounces();
};

#endif
