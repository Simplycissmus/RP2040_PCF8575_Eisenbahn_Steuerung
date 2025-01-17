// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "ButtonHandler.h"
#include "StartupManager.h"

// Instanzen
StateManager stateManager;
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;
ButtonHandler buttonHandler(stateManager, haltepunktsteuerung);
StartupManager startupManager;

// Timer für Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

// Vollständige Status-Umsetzung bei Zustandswechsel
void setFullState(SystemState newState) {
    // Alle relevanten LEDs ausschalten
    PinConfig::setLED("L_C",  false);
    PinConfig::setLED("L_D",  false);
    PinConfig::setLED("L_D1", false);
    PinConfig::setLED("L_D2", false);
    PinConfig::setLED("L_D3", false);
    PinConfig::setLED("L_D4", false);

    // Zustand setzen
    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setLED("L_C", true); // LED C an
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
            break;

        case SystemState::STATE_D:
            PinConfig::setLED("L_D", true); // LED D an
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D);
            break;

        case SystemState::STATE_D1:
            PinConfig::setLED("L_D1", true);
            weichensteuerung.setFahrstrasseD1();
            break;

        case SystemState::STATE_D2:
            PinConfig::setLED("L_D2", true);
            weichensteuerung.setFahrstrasseD2();
            break;

        case SystemState::STATE_D3:
            PinConfig::setLED("L_D3", true);
            weichensteuerung.setFahrstrasseD3();
            break;

        case SystemState::STATE_D4:
            PinConfig::setLED("L_D4", true);
            weichensteuerung.setFahrstrasseD4();
            break;

        default:
            break;
    }
}

void setup() {
    startupManager.initialize();
    startupManager.runStartupSequence();

    // Starte im Grundzustand C
    stateManager.setState(SystemState::STATE_C);
    setFullState(SystemState::STATE_C); // Zustand initial setzen

    Serial.println(F("System bereit"));
}

void loop() {
    // 1) Schau, ob ein neuer Zustand angefordert wird
    SystemState newState = buttonHandler.handleButtons();
    if (newState != stateManager.getCurrentState()) {
        // Zustand aktualisieren
        stateManager.setState(newState);
        setFullState(newState); // Nur bei Änderung neu setzen!
    }

    // 2) Haltepunkte (T_1A–T_11A, T_1B–T_11B) verarbeiten
    buttonHandler.handleHaltepunktButtons();

    // 3) Weichen updaten (Impulsdauer)
    weichensteuerung.update();

    // 4) Debug (I2C etc.)
    unsigned long now = millis();
    if (now - lastDebugTime >= debugInterval) {
        lastDebugTime = now;
        // Optional: Debug-Infos z. B. I2C-Status, aktueller State
        Serial.print(F("Aktueller State: "));
        Serial.println(stateManager.getStateName());
    }
}