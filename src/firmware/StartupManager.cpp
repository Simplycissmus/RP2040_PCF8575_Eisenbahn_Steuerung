// src/firmware/StartupManager.cpp
//
// LED-test sequence as a non-blocking state machine. Step indices encode
// (LED, action, hold time). update() advances exactly one step at a time
// when its scheduled millis() arrives — between calls the main loop()
// keeps servicing HTTP, so the live webapp's /api/state poll observes
// every L_C → L_D → L_D1 … transition instead of jumping from "off" to
// "all off" at the end.

#include "StartupManager.h"
#include <Wire.h>
#include <Arduino.h>

namespace {
constexpr const char* LED_NAMES[6] = { "L_C", "L_D", "L_D1", "L_D2", "L_D3", "L_D4" };
constexpr int        LED_COUNT     = 6;
constexpr int        STEPS_LED_WALK = LED_COUNT * 2;   // on/off per LED
constexpr int        STEPS_BLINK    = 4;               // on/off/on/off all-LEDs
}

StartupManager::StartupManager() : active(false), step(0), nextStepAt(0) {}

// Boot-path: behaves exactly like V1 (blocking) — used once from setup()
// before the HTTP server is online, so polling isn't expecting responses
// during this window. Internally drives the same state machine; saves
// duplication of the per-step LED-toggle logic.
void StartupManager::startSequence() {
    Serial.println(F("Starte LED Test-Sequenz..."));
    begin();
    while (active) {
        update();
        delay(10);
    }
    Serial.println(F("LED Test-Sequenz abgeschlossen."));
}

void StartupManager::begin() {
    active = true;
    step = 0;
    nextStepAt = millis();
    for (int i = 0; i < LED_COUNT; ++i) PinConfig::setLED(LED_NAMES[i], false);
}

bool StartupManager::isActive() const { return active; }

void StartupManager::update() {
    if (!active) return;
    unsigned long now = millis();
    if ((long)(now - nextStepAt) < 0) return;

    if (step < STEPS_LED_WALK) {
        int  ledIdx = step / 2;
        bool on     = (step % 2 == 0);
        PinConfig::setLED(LED_NAMES[ledIdx], on);
        nextStepAt = now + (on ? 100 : 50);
        ++step;
        return;
    }

    int blinkStep = step - STEPS_LED_WALK;
    if (blinkStep < STEPS_BLINK) {
        bool on = (blinkStep % 2 == 0);
        for (int i = 0; i < LED_COUNT; ++i) PinConfig::setLED(LED_NAMES[i], on);
        nextStepAt = now + 200;
        ++step;
        return;
    }

    // Final step: clear HP-LEDs and stop.
    for (int i = 1; i <= 11; ++i) {
        String n = "L_" + String(i) + "A";
        PinConfig::setLED(n.c_str(), false);
    }
    Serial.println(F("Haltepunkt-LEDs initial ausgeschaltet."));
    active = false;
    step = 0;
}
