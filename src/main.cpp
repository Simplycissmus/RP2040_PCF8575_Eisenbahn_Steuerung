// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"

// Instanzen
StateManager stateManager;
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;

// Timer für Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

// Liste aller LED-Namen zur Startsequenz
const char* ledNames[] = {
    "L_C", "L_D",
    "L_1A", "L_2A", "L_3A", "L_4A", "L_5A",
    "L_6A", "L_7A", "L_8A", "L_9A", "L_10A",
    "L_11A", "L_D1", "L_D2", "L_D3", "L_D4"
};
const int totalLEDs = sizeof(ledNames) / sizeof(ledNames[0]);

// Startsequenz
void startSequence() {
    Serial.println(F("Starte Startsequenz..."));
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);  // LED einschalten (active LOW)
        delay(100);
        PinConfig::setLED(ledNames[i], false); // LED ausschalten
        delay(50);
    }

    // Alle LEDs blinken zweimal zur Bestätigung
    for (int blink = 0; blink < 2; blink++) {
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], true);
        }
        delay(200);
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], false);
        }
        delay(200);
    }
    Serial.println(F("Startsequenz abgeschlossen."));
}

// Liest Taster und bestimmt den neuen Zustand
SystemState handleInputs() {
    if (PinConfig::isButtonPressed("T_C"))  return SystemState::STATE_C;
    if (PinConfig::isButtonPressed("T_D"))  return SystemState::STATE_D;
    if (PinConfig::isButtonPressed("T_D1")) return SystemState::STATE_D1;
    if (PinConfig::isButtonPressed("T_D2")) return SystemState::STATE_D2;
    if (PinConfig::isButtonPressed("T_D3")) return SystemState::STATE_D3;
    if (PinConfig::isButtonPressed("T_D4")) return SystemState::STATE_D4;
    // Keine Änderung
    return stateManager.getCurrentState();
}

// Vollständige Status-Umsetzung bei Zustandwechsel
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
    Serial.begin(115200);
    Serial.println(F("Eisenbahnsteuerung Start"));

    // Pins (RP2040) + I2C (Extender) initialisieren
    PinConfig::initializePins();
    Wire.begin();
    PinConfig::initializeExpanders();

    // Startsequenz
    startSequence();

    // Starte im Grundzustand C
    stateManager.setState(SystemState::STATE_C);
    setFullState(SystemState::STATE_C);

    Serial.println(F("System bereit"));
}

void loop() {
    // 1) Schau, ob ein neuer Zustand angefordert wird
    SystemState newState = handleInputs();
    if (newState != stateManager.getCurrentState()) {
        // Zustand aktualisieren
        stateManager.setState(newState);
        setFullState(newState);
        delay(10); // Kurze Pause
    }

    // 2) Haltepunkte (T_1A–T_11A, T_1B–T_11B) verarbeiten
    haltepunktsteuerung.processHaltepunkte();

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
    delay(5);
}
