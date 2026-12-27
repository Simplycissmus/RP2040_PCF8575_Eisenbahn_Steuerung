// src/firmware/ButtonHandler.cpp
//
// Identical to V1 src/ButtonHandler.cpp; only PinConfig::getPinByName()
// returns ESP32-S3 GPIOs instead of RP2040 GP0..GP7. Bounce2 is used the
// same way (50 ms interval, falling-edge detection).

#include "ButtonHandler.h"
#include "StateManager.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h>

ButtonHandler::ButtonHandler(StateManager& sm, Haltepunktsteuerung& hp)
    : stateManager(sm), haltepunktsteuerung(hp), lastButtonPressed("") {
    // Do NOT call initializeBounces() here — Bounce2::attach() invokes
    // pinMode() and on ESP32 the GPIO HAL isn't ready before setup().
}

void ButtonHandler::begin() {
    initializeBounces();
}

static void attachByName(Bounce& b, const char* name) {
    const Pin* p = PinConfig::getPinByName(name);
    if (p && p->deviceType == DeviceType::ESP32_GPIO) {
        b.attach(p->number, INPUT_PULLUP);
        b.interval(50);
    } else {
        Serial.print(F("[ButtonHandler] Pin nicht gefunden: "));
        Serial.println(name);
    }
}

void ButtonHandler::initializeBounces() {
    attachByName(bounceT_C,  "T_C");
    attachByName(bounceT_D,  "T_OP");
    attachByName(bounceT_D1, "T_D1");
    attachByName(bounceT_D2, "T_D2");
    attachByName(bounceT_D3, "T_D3");
    attachByName(bounceT_D4, "T_D4");
}

SystemState ButtonHandler::handleMainButtons() {
    SystemState newState = SystemState::STATE_UNKNOWN;

    bounceT_C.update();
    bounceT_D.update();
    bounceT_D1.update();
    bounceT_D2.update();
    bounceT_D3.update();
    bounceT_D4.update();

    if (bounceT_C.fell()) {
        newState = SystemState::STATE_C; lastButtonPressed = "T_C";
        Serial.println(F("[ButtonHandler] Taste C gedrückt"));
    } else if (bounceT_D.fell()) {
        newState = SystemState::STATE_D; lastButtonPressed = "T_OP";
        Serial.println(F("[ButtonHandler] Taste OP gedrückt"));
    } else if (bounceT_D1.fell()) {
        newState = SystemState::STATE_D1; lastButtonPressed = "T_D1";
        Serial.println(F("[ButtonHandler] Taste D1 gedrückt"));
    } else if (bounceT_D2.fell()) {
        newState = SystemState::STATE_D2; lastButtonPressed = "T_D2";
        Serial.println(F("[ButtonHandler] Taste D2 gedrückt"));
    } else if (bounceT_D3.fell()) {
        newState = SystemState::STATE_D3; lastButtonPressed = "T_D3";
        Serial.println(F("[ButtonHandler] Taste D3 gedrückt"));
    } else if (bounceT_D4.fell()) {
        newState = SystemState::STATE_D4; lastButtonPressed = "T_D4";
        Serial.println(F("[ButtonHandler] Taste D4 gedrückt"));
    }

    return newState;
}

void ButtonHandler::handleHaltepunktButtons() {
    uint16_t ext1 = haltepunktsteuerung.readExtender(0x20);
    uint16_t ext2 = haltepunktsteuerung.readExtender(0x21);

    // Falling-Edge-Detection: nur Bits die diesmal NEU LOW sind sollen
    // den LED-Toggle auslösen. Sonst:
    //   (a) bei gehaltenem Taster würde jeder loop()-Tick die LED neu setzen
    //   (b) ein I²C-Glitch der 0x0000 zurückgibt würde ALLE 11 LEDs auf
    //       einmal triggern (carry-over Bug aus V1).
    // Berechnet: falling-edge = (prev=HIGH=1) UND (curr=LOW=0)
    //          = prev & ~curr
    uint16_t falling1 = prevExt1 & ~ext1;
    uint16_t falling2 = prevExt2 & ~ext2;
    prevExt1 = ext1;
    prevExt2 = ext2;

    // Bit numbering identical to V1: T_iA at bit i (i=0..10).
    for (int i = 0; i < 11; i++) {
        if (falling1 & ((uint16_t)1 << i)) {
            haltepunktsteuerung.setHaltepunktLED(i + 1, true);
            lastButtonPressed = "T_" + String(i + 1) + "A";
            Serial.print(F("[ButtonHandler] Haltepunkt "));
            Serial.print(i + 1);
            Serial.println(F("A aktiviert (grün)"));
        }
    }
    for (int i = 0; i < 11; i++) {
        if (falling2 & ((uint16_t)1 << i)) {
            haltepunktsteuerung.setHaltepunktLED(i + 1, false);
            lastButtonPressed = "T_" + String(i + 1) + "B";
            Serial.print(F("[ButtonHandler] Haltepunkt "));
            Serial.print(i + 1);
            Serial.println(F("B aktiviert (rot)"));
        }
    }
}

const char* ButtonHandler::getLastButtonPressed() const {
    return lastButtonPressed.c_str();
}

SystemState ButtonHandler::simulateMainButton(const char* name) {
    if (!name) return SystemState::STATE_UNKNOWN;
    SystemState s = SystemState::STATE_UNKNOWN;
    if      (strcmp(name, "T_C")  == 0) s = SystemState::STATE_C;
    else if (strcmp(name, "T_OP") == 0) s = SystemState::STATE_D;
    else if (strcmp(name, "T_D")  == 0) s = SystemState::STATE_D;  // alias
    else if (strcmp(name, "T_D1") == 0) s = SystemState::STATE_D1;
    else if (strcmp(name, "T_D2") == 0) s = SystemState::STATE_D2;
    else if (strcmp(name, "T_D3") == 0) s = SystemState::STATE_D3;
    else if (strcmp(name, "T_D4") == 0) s = SystemState::STATE_D4;
    if (s != SystemState::STATE_UNKNOWN) {
        lastButtonPressed = name;
        Serial.print(F("[ButtonHandler/SIM] "));
        Serial.println(name);
    }
    return s;
}

unsigned ButtonHandler::pressedModeKeys() {
    unsigned count = 0;
    for (auto *key : {&bounceT_C, &bounceT_D, &bounceT_D1, &bounceT_D2, &bounceT_D3, &bounceT_D4})
        if (key->read() == LOW) ++count;
    return count;
}
