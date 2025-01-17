// include/Utilities.h
#ifndef UTILITIES_H
#define UTILITIES_H

#include <Arduino.h>

// Klasse für Hilfsfunktionen
class Utilities {
public:
    // Debounce-Funktion für Taster
    static bool debounceButton(bool currentState, bool& lastState, unsigned long& lastDebounceTime, unsigned long debounceDelay);

    // Fehlerbehandlung
    static void handleError(const char* errorMessage);
};

#endif // UTILITIES_H
