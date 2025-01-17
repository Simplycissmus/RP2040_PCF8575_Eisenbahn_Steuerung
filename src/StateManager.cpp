// src/StateManager.cpp
#include "StateManager.h"

// Konstruktor
StateManager::StateManager() : currentState(SystemState::STATE_C) {}

// Getter für den aktuellen Zustand
SystemState StateManager::getCurrentState() const {
    return currentState;
}

// Setter für den Zustand
void StateManager::setState(SystemState newState) {
    currentState = newState;
    // Zusätzliche Logik bei Zustandsänderung kann hier hinzugefügt werden
}

// Gibt den Namen des aktuellen Zustands als String zurück
const char* StateManager::getStateName() const {
    switch(currentState) {
        case SystemState::STATE_C:
            return "STATE_C";
        case SystemState::STATE_D:
            return "STATE_D";
        case SystemState::STATE_D1:
            return "STATE_D1";
        case SystemState::STATE_D2:
            return "STATE_D2";
        case SystemState::STATE_D3:
            return "STATE_D3";
        case SystemState::STATE_D4:
            return "STATE_D4";
        default:
            return "UNKNOWN";
    }
}
