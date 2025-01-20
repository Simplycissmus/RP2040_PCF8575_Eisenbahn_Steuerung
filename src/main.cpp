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
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;
StateManager stateManager(weichensteuerung, haltepunktsteuerung);
ButtonHandler buttonHandler(stateManager, haltepunktsteuerung);
StartupManager startupManager;

// Timer für Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

// Variable zur Speicherung des letzten gedrückten Buttons
String lastButtonPress = "None";

// Variable zur Speicherung des aktuellen Systemzustands
SystemState currentSystemState = SystemState::STATE_UNKNOWN;

void setup() {
    Serial.begin(115200);
    Serial.println(F("=== SYSTEM START ==="));  // Klar erkennbare Markierung

    // Debug nach jedem wichtigen Schritt
    Serial.println(F("1. Initialisiere Pins"));
    PinConfig::initializePins();

    Serial.println(F("2. Starte I2C"));
    Wire.begin();

    Serial.println(F("3. Initialisiere Expander"));
    PinConfig::initializeExpanders();

    Serial.println(F("4. Starte LED-Sequenz"));
    startupManager.startSequence();

    Serial.println(F("5. Setze Grundzustand C"));
    stateManager.setState(SystemState::STATE_C);
    currentSystemState = SystemState::STATE_C;

    Serial.println(F("=== SYSTEM BEREIT ==="));
}

void loop() {
    // 1) Schau, ob eine Haupttaste gedrückt wurde
    SystemState newState = buttonHandler.handleMainButtons();

    if (newState != SystemState::STATE_UNKNOWN && newState != currentSystemState) { // Prüfe, ob eine Aktion angefordert wurde und sich der Zustand geändert hat
        stateManager.setState(newState);
        currentSystemState = newState;
        // Aktualisiere die letzte Button-Press Variable
        lastButtonPress = buttonHandler.getLastButtonPressed();
        delay(10); // Kurze Pause
    }

    // 2) Haltepunkte (T_1A–T_11A, T_1B–T_11B) verarbeiten
    buttonHandler.handleHaltepunktButtons(); // Aufruf der neuen Funktion im ButtonHandler

    // 3) Weichen updaten (Impulsdauer)
    weichensteuerung.update();

    // 4) Debug (I2C etc.)
    unsigned long now = millis();
    if (now - lastDebugTime >= debugInterval) {
        lastDebugTime = now;

        // Serial Output:
        // 1. Last I2C Input (lastButtonPress)
        // 2. Last switched pins (from weichensteuerung)
        // 3. Haltepunkt Status
        // 4. I2C Status der Expander

        // 1. Last I2C Input
        Serial.print(F("[I2C] Letzte Taste gedrückt: "));
        Serial.println(lastButtonPress);

        // 2. Last switched pins
        String switchedPinsInfo;
        weichensteuerung.getLastSwitchedPins(switchedPinsInfo);
        Serial.println(switchedPinsInfo);

        // 3. Haltepunkt Status
        String haltepunktStatus = haltepunktsteuerung.getHaltepunktStatus();
        Serial.println(haltepunktStatus);

        // 4. I2C Status der Expander
        String i2cStatus = PinConfig::getI2CStatus();
        Serial.println(i2cStatus);

        Serial.println(F("================================="));
    }
}
