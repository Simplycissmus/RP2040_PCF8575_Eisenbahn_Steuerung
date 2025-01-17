// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "ButtonHandler.h"
#include "StartupManager.h" // Nur .h-Datei inkludieren!


// Instanzen
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;
StateManager stateManager(weichensteuerung, haltepunktsteuerung); // Instanz der neuen Klasse
ButtonHandler buttonHandler(stateManager, haltepunktsteuerung);
StartupManager startupManager;

// Timer für Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

void setup() {
    startupManager.initialize();
    startupManager.runStartupSequence();

    // Starte im Grundzustand C
    stateManager.setState(SystemState::STATE_C);

    Serial.println(F("System bereit"));
}

void loop() {
    // 1) Schau, ob ein neuer Zustand angefordert wird
    SystemState newState = buttonHandler.handleButtons();
    if (newState != stateManager.getCurrentState()) {
        // Zustand aktualisieren
        stateManager.setState(newState);

        // Debug-Ausgabe: Zustandsänderung
        Serial.print(F("Zustandswechsel zu: "));
        Serial.print(stateManager.getStateName());
        Serial.print(F(" ausgelöst durch: "));

        // Ausgelöst durch welche Tasten?
        if (newState == SystemState::STATE_C) Serial.print(F("T_C"));
        if (newState == SystemState::STATE_D) Serial.print(F("T_D"));
        if (newState == SystemState::STATE_D1) Serial.print(F("T_D1"));
        if (newState == SystemState::STATE_D2) Serial.print(F("T_D2"));
        if (newState == SystemState::STATE_D3) Serial.print(F("T_D3"));
        if (newState == SystemState::STATE_D4) Serial.print(F("T_D4"));
        Serial.println();
    }

    // 2) Haltepunkte (T_1A–T_11A, T_1B–T_11B) verarbeiten
    buttonHandler.handleHaltepunktButtons();

    // 3) Weichen updaten (Impulsdauer)
    weichensteuerung.update();

    // 4) Fehler-Debugging (I2C etc.) - nur bei Bedarf
    unsigned long now = millis();
    if (now - lastDebugTime >= debugInterval) {
        lastDebugTime = now;

        // Beispiel: Fehler beim Lesen von Extender 0x20
        uint16_t extState = haltepunktsteuerung.readExtender(0x20);
        if (extState == 0xEEEE) {
            Serial.println(F("FEHLER: I2C Lesefehler Extender 0x20"));
        }
    }
}