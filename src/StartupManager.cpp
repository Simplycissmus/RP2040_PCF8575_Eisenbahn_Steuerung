// src/StartupManager.cpp

#include "StartupManager.h"
#include <Wire.h>
#include <Arduino.h>

StartupManager::StartupManager() {}

void StartupManager::startSequence() {
    Serial.println(F("Starte LED Test-Sequenz..."));

    // Liste aller LED-Namen zur Startsequenz
    const char* ledNames[] = {
        "L_C", "L_D",
        "L_1A", "L_2A", "L_3A", "L_4A", "L_5A",
        "L_6A", "L_7A", "L_8A", "L_9A", "L_10A",
        "L_11A", "L_D1", "L_D2", "L_D3", "L_D4"
    };
    const int totalLEDs = sizeof(ledNames) / sizeof(ledNames[0]);

    // Einzeln durchschalten
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);  // LED einschalten (active LOW)
        delay(100);
        PinConfig::setLED(ledNames[i], false); // LED ausschalten
        delay(50);
    }

    // Alle LEDs blinken zweimal zur Bestätigung
    for (int blink = 0; blink < 2; blink++) {
        // Alle an
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], true);
        }
        delay(200);
        // Alle aus
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], false);
        }
        delay(200);
    }

    Serial.println(F("LED Test-Sequenz abgeschlossen."));
}
