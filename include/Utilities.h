// include/Utilities.h
#ifndef UTILITIES_H
#define UTILITIES_H

#include <Arduino.h>

class Utilities {
public:
    // Debounce-Funktion für Taster
    static bool debounceButton(bool currentState, bool& lastState, 
                               unsigned long& lastDebounceTime, 
                               unsigned long debounceDelay);

    // Fehlerbehandlung - jetzt nur noch Logging
    static void handleError(const char* errorMessage);
};

#endif // UTILITIES_H
