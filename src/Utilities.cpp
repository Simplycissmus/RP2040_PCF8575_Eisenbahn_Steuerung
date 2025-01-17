// src/Utilities.cpp
#include "Utilities.h"
#include <Arduino.h>

// Implementierung der Debounce-Funktion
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

// Implementierung der Fehlerbehandlung
void Utilities::handleError(const char* errorMessage) {
    Serial.println(errorMessage);
    // Weitere Fehlerbehandlung kann hier hinzugefügt werden
    while (1) {
        delay(1000); // Endlosschleife bei schwerwiegenden Fehlern
    }
}
