// include/SystemState.h
#ifndef SYSTEMSTATE_H
#define SYSTEMSTATE_H

// Enum für Systemzustände
enum class SystemState {
    STATE_C,        // Schaltung durch Button C (T_C)
    STATE_D,        // Schaltung durch Button OP (T_OP)
    STATE_D1,       // Fahrstraße 1 (T_D1)
    STATE_D2,       // Fahrstraße 2 (T_D2)
    STATE_D3,       // Fahrstraße 3 (T_D3)
    STATE_D4,       // Fahrstraße 4 (T_D4)
    STATE_UNKNOWN   // Unbekannter Zustand für Aktionen
};

#endif // SYSTEMSTATE_H
