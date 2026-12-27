// src/firmware/StartupManager.h
//
// LED-test sequence on Mode-LEDs (L_C, L_D, L_D1..D4). Non-blocking
// state machine: begin() kicks off, update() must be called from loop()
// to advance one step at a time when scheduled. Each transition is
// observable via /api/state polling because loop() keeps servicing HTTP
// between steps. The legacy blocking startSequence() is preserved for
// the boot path where polling isn't running yet.
#ifndef FW_STARTUPMANAGER_H
#define FW_STARTUPMANAGER_H

#include <Arduino.h>
#include "PinConfig.h"

class StartupManager {
public:
    StartupManager();

    // Boot-path: spins the full sequence with delay() inline. Used once
    // from setup() before the HTTP server starts handling requests.
    void startSequence();

    // Runtime-path: arms the non-blocking sequence. Subsequent update()
    // calls will drive it. Total wall-clock duration ≈ 1700 ms but loop()
    // is never blocked > a few ms at a time, so the polled /api/state
    // shows every LED transition.
    void begin();
    void update();
    bool isActive() const;

private:
    bool          active;
    uint16_t      step;
    unsigned long nextStepAt;
};

#endif
