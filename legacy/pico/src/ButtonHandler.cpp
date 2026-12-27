// src/ButtonHandler.cpp

#include "ButtonHandler.h"
#include "StateManager.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h>
#include <Bounce2.h>

ButtonHandler::ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung)
    : stateManager(stateManager), haltepunktsteuerung(haltepunktsteuerung), lastButtonPressed("") {
    initializeBounces();
}

void ButtonHandler::initializeBounces() {
    // Initialisiere Bounce-Objekte für jede Haupttaste
    const Pin* pinT_C = PinConfig::getPinByName("T_C");
    if(pinT_C) {
        bounceT_C.attach(pinT_C->number, INPUT_PULLUP);
        bounceT_C.interval(50);
    } else {
        Serial.println(F("Error: Pin T_C nicht gefunden!"));
    }

    const Pin* pinT_D = PinConfig::getPinByName("T_OP"); // 'T_OP' statt 'T_D'
    if(pinT_D) {
        bounceT_D.attach(pinT_D->number, INPUT_PULLUP);
        bounceT_D.interval(50);
    } else {
        Serial.println(F("Error: Pin T_OP nicht gefunden!"));
    }

    const Pin* pinT_D1 = PinConfig::getPinByName("T_D1");
    if(pinT_D1) {
        bounceT_D1.attach(pinT_D1->number, INPUT_PULLUP);
        bounceT_D1.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D1 nicht gefunden!"));
    }

    const Pin* pinT_D2 = PinConfig::getPinByName("T_D2");
    if(pinT_D2) {
        bounceT_D2.attach(pinT_D2->number, INPUT_PULLUP);
        bounceT_D2.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D2 nicht gefunden!"));
    }

    const Pin* pinT_D3 = PinConfig::getPinByName("T_D3");
    if(pinT_D3) {
        bounceT_D3.attach(pinT_D3->number, INPUT_PULLUP);
        bounceT_D3.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D3 nicht gefunden!"));
    }

    const Pin* pinT_D4 = PinConfig::getPinByName("T_D4");
    if(pinT_D4) {
        bounceT_D4.attach(pinT_D4->number, INPUT_PULLUP);
        bounceT_D4.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D4 nicht gefunden!"));
    }
}

SystemState ButtonHandler::handleMainButtons() {
    SystemState newState = SystemState::STATE_UNKNOWN;

    // Aktualisiere alle Bounce-Objekte
    bounceT_C.update();
    bounceT_D.update();
    bounceT_D1.update();
    bounceT_D2.update();
    bounceT_D3.update();
    bounceT_D4.update();

    // Bei JEDEM Tastendruck die Aktion ausführen, unabhängig vom aktuellen Zustand
    if (bounceT_C.fell()) {
        newState = SystemState::STATE_C;
        lastButtonPressed = "T_C";
        // Immer die Weichen schalten, auch wenn wir bereits in STATE_C sind
        stateManager.setState(SystemState::STATE_C);
        Serial.println(F("[ButtonHandler] Taste C gedrückt"));
    }
    else if (bounceT_D.fell()) {
        newState = SystemState::STATE_D;
        lastButtonPressed = "T_OP"; // 'T_OP' statt 'T_D'
        stateManager.setState(SystemState::STATE_D);
        Serial.println(F("[ButtonHandler] Taste OP gedrückt"));
    }
    else if (bounceT_D1.fell()) {
        newState = SystemState::STATE_D1;
        lastButtonPressed = "T_D1";
        stateManager.setState(SystemState::STATE_D1);
        Serial.println(F("[ButtonHandler] Taste D1 gedrückt"));
    }
    else if (bounceT_D2.fell()) {
        newState = SystemState::STATE_D2;
        lastButtonPressed = "T_D2";
        stateManager.setState(SystemState::STATE_D2);
        Serial.println(F("[ButtonHandler] Taste D2 gedrückt"));
    }
    else if (bounceT_D3.fell()) {
        newState = SystemState::STATE_D3;
        lastButtonPressed = "T_D3";
        stateManager.setState(SystemState::STATE_D3);
        Serial.println(F("[ButtonHandler] Taste D3 gedrückt"));
    }
    else if (bounceT_D4.fell()) {
        newState = SystemState::STATE_D4;
        lastButtonPressed = "T_D4";
        stateManager.setState(SystemState::STATE_D4);
        Serial.println(F("[ButtonHandler] Taste D4 gedrückt"));
    }

    return newState;
}

void ButtonHandler::handleHaltepunktButtons() {
    // Extender 1 (0x20) -> T_1A..T_11A
    uint16_t ext1_state = haltepunktsteuerung.readExtender(0x20);
    // Extender 2 (0x21) -> T_1B..T_11B
    uint16_t ext2_state = haltepunktsteuerung.readExtender(0x21);

    // Grüne Taster A => LED an
    for (int i = 0; i < 11; i++) {
        if (!(ext1_state & (1 << i))) {
            // T_iA gedrückt => LED an
            haltepunktsteuerung.setHaltepunktLED(i + 1, true);
            lastButtonPressed = "T_" + String(i + 1) + "A";
            Serial.print(F("[ButtonHandler] Haltepunkt "));
            Serial.print(i + 1);
            Serial.println(F("A aktiviert (grün)"));
        }
    }

    // Rote Taster B => LED aus
    for (int i = 0; i < 11; i++) {
        if (!(ext2_state & (1 << i))) {
            // T_iB gedrückt => LED aus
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
