// include/SystemState.h
#ifndef SYSTEMSTATE_H
#define SYSTEMSTATE_H

// Enum für Systemzustände
enum class SystemState {
    STATE_C,        // Schaltung durch Button C
    STATE_D,        // Schaltung durch Button D
    STATE_D1,       // Fahrstraße 1
    STATE_D2,       // Fahrstraße 2
    STATE_D3,       // Fahrstraße 3
    STATE_D4,       // Fahrstraße 4
    STATE_UNKNOWN   // Unbekannter Zustand für Aktionen
};

#endif // SYSTEMSTATE_H
