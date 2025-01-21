// src/StartupManager.cpp

#include "StartupManager.h"
#include <Wire.h>
#include <Arduino.h>

StartupManager::StartupManager() {}

void StartupManager::startSequence() {
    Serial.println(F("Starte LED Test-Sequenz..."));

    // Liste aller LED-Namen zur Startsequenz *OHNE* Haltepunkt LEDs
    const char* ledNames[] = {
        "L_C", "L_D",
        "L_D1", "L_D2", "L_D3", "L_D4"
    };
    const int totalLEDs = sizeof(ledNames) / sizeof(ledNames[0]);

    // Einzeln durchschalten (nur die LEDs in ledNames)
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);  // LED einschalten (active LOW)
        delay(100);
        PinConfig::setLED(ledNames[i], false); // LED ausschalten
        delay(50);
    }

    // Alle LEDs in ledNames blinken zweimal zur Bestätigung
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

    // LEDs der Haltepunkte initial ausschalten (sicherheitshalber)
    for (int i = 1; i <= 11; i++) {
        String ledName = "L_" + String(i) + "A";
        PinConfig::setLED(ledName.c_str(), false);
    }
    Serial.println(F("Haltepunkt-LEDs initial ausgeschaltet."));
}