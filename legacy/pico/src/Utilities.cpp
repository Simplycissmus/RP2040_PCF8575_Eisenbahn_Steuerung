// src/Utilities.cpp
#include "Utilities.h"
#include <Arduino.h>

bool Utilities::debounceButton(bool currentState, bool& lastState, 
                               unsigned long& lastDebounceTime, 
                               unsigned long debounceDelay) {
    bool debounced = false;
    unsigned long currentTime = millis();

    if (currentState != lastState) {
        lastDebounceTime = currentTime;
    }

    if ((currentTime - lastDebounceTime) > debounceDelay) {
        if (currentState != lastState) {
            lastState = currentState;
            debounced = true;
        }
    }

    return debounced;
}

void Utilities::handleError(const char* errorMessage) {
    Serial.print(F("FEHLER: "));
    Serial.println(errorMessage);
    // Statt Endlosschleife nur Logging
    // System kann weiterlaufen
}
