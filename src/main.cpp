// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "Utilities.h"

// Instanziierung der Manager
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

// Funktion zur Durchführung der Startsequenz
void startSequence() {
    Serial.println(F("Starte lustige Startsequenz..."));
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);  // LED einschalten
        delay(100);                            // 100 ms warten
        PinConfig::setLED(ledNames[i], false); // LED ausschalten
        delay(50);                             // 50 ms warten
    }

    // Alle LEDs blinken zweimal zur Bestätigung
    for (int blink = 0; blink < 2; blink++) {
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], true);  // LED einschalten
        }
        delay(200);
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], false); // LED ausschalten
        }
        delay(200);
    }
    Serial.println(F("Startsequenz abgeschlossen."));
}

// Funktion zur Verarbeitung der Eingaben und Bestimmung des neuen Zustands
SystemState handleInputs() {
    // Lesen Sie die Tastereingänge und bestimmen Sie den neuen Zustand

    // Beispiel: Wenn T_C gedrückt, setze auf STATE_C
    if (PinConfig::isButtonPressed("T_C")) {
        return SystemState::STATE_C;
    }

    // Wenn T_D gedrückt, setze auf STATE_D
    if (PinConfig::isButtonPressed("T_D")) {
        return SystemState::STATE_D;
    }

    // Fahrstrassen-Taster
    if (PinConfig::isButtonPressed("T_D1")) {
        return SystemState::STATE_D1;
    }
    if (PinConfig::isButtonPressed("T_D2")) {
        return SystemState::STATE_D2;
    }
    if (PinConfig::isButtonPressed("T_D3")) {
        return SystemState::STATE_D3;
    }
    if (PinConfig::isButtonPressed("T_D4")) {
        return SystemState::STATE_D4;
    }

    // Kein Zustandswechsel
    return stateManager.getCurrentState();
}

void setup() {
    Serial.begin(115200);
    Serial.println(F("Eisenbahnsteuerung Start"));

    // Initialisiere die Pin-Konfiguration
    PinConfig::initializePins();

    // I2C starten
    Wire.begin();

    // Expander initialisieren
    PinConfig::initializeExpanders();

    // Führe die lustige Startsequenz aus
    startSequence();

    // Starte im Grundzustand
    stateManager.setState(SystemState::STATE_C);
    haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);

    Serial.println(F("System bereit"));
}

void loop() {
    // Eingaben verarbeiten
    SystemState newState = handleInputs();
    if (newState != stateManager.getCurrentState()) {
        stateManager.setState(newState);
        // Zustandswechsel
        switch (newState) {
            case SystemState::STATE_C:
                haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
                break;
            case SystemState::STATE_D:
                haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D);
                break;
            case SystemState::STATE_D1:
                weichensteuerung.setFahrstrasseD1();
                break;
            case SystemState::STATE_D2:
                weichensteuerung.setFahrstrasseD2();
                break;
            case SystemState::STATE_D3:
                weichensteuerung.setFahrstrasseD3();
                break;
            case SystemState::STATE_D4:
                weichensteuerung.setFahrstrasseD4();
                break;
            default:
                break;
        }
    }

    // Haltepunkte verarbeiten
    haltepunktsteuerung.processHaltepunkte();

    // Weichen aktualisieren
    weichensteuerung.update();

    // Debug-Ausgabe
    unsigned long currentMillis = millis();
    if (currentMillis - lastDebugTime >= debugInterval) {
        lastDebugTime = currentMillis;

        // I2C Status überprüfen
        const uint8_t i2cAddresses[] = {0x20, 0x21, 0x22};
        const char* addressNames[] = {"Extender1 (0x20)", "Extender2 (0x21)", "Extender3 (0x22)"};
        Serial.println(F("----- Debug Information -----"));

        for (int i = 0; i < 3; i++) {
            Wire.beginTransmission(i2cAddresses[i]);
            uint8_t error = Wire.endTransmission();
            if (error == 0) {
                Serial.print(addressNames[i]);
                Serial.println(F(": OK"));
            } else {
                Serial.print(addressNames[i]);
                Serial.print(F(": Error "));
                Serial.println(error);
            }
        }

        // Aktuellen Zustand ausgeben
        Serial.print(F("Current State: "));
        Serial.println(stateManager.getStateName());

        Serial.println(F("------------------------------"));
    }

    delay(10); // Kleine Pause für Stabilität
}