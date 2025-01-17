// src/Utilities.cpp
#include "Utilities.h"
#include <Arduino.h>

bool Utilities::debounceButton(bool currentState, bool& lastState, unsigned long& lastDebounceTime, unsigned long debounceDelay) {
    if (currentState != lastState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (currentState != lastState) {
            lastState = currentState;
            return true;
        }
    }

    return false;
}

void Utilities::handleError(const char* errorMessage) {
    Serial.print(F("FEHLER: "));
    Serial.println(errorMessage);
    // Statt Endlosschleife nur Logging
    // System kann weiterlaufen
}
