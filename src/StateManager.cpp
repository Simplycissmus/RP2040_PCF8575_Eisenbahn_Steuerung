// Datei: src/StateManager.cpp

#include "StateManager.h"
#include "Haltepunktsteuerung.h"
#include "Weichensteuerung.h"
#include "PinConfig.h"

// Konstruktor
StateManager::StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung)
    : currentState(SystemState::STATE_C), weichensteuerung(weichensteuerung), haltepunktsteuerung(haltepunktsteuerung) {}

// Getter für den aktuellen Zustand
SystemState StateManager::getCurrentState() const {
    return currentState;
}

// Setter für den Zustand
void StateManager::setState(SystemState newState) {
    currentState = newState;
    setFullState(newState);
}

// Gibt den Namen des aktuellen Zustands als String zurück
const char* StateManager::getStateName() const {
    switch (currentState) {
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
        case SystemState::STATE_UNKNOWN:
            return "STATE_UNKNOWN";
        default:
            return "UNKNOWN";
    }
}

// Vollständige Status-Umsetzung bei Zustandwechsel oder Aktion
void StateManager::setFullState(SystemState newState) {
    // Alle relevanten LEDs ausschalten
    PinConfig::setLED("L_C",  false);
    PinConfig::setLED("L_D",  false);
    PinConfig::setLED("L_D1", false);
    PinConfig::setLED("L_D2", false);
    PinConfig::setLED("L_D3", false);
    PinConfig::setLED("L_D4", false);

    // Zustand setzen oder Aktion durchführen
    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setLED("L_C", true); // LED C an
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
            break;

        case SystemState::STATE_D:
            PinConfig::setLED("L_D", true); // LED D an
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D);
            break;

        case SystemState::STATE_D1:
            PinConfig::setLED("L_D1", true);
            weichensteuerung.setFahrstrasseD1();
            break;

        case SystemState::STATE_D2:
            PinConfig::setLED("L_D2", true);
            weichensteuerung.setFahrstrasseD2();
            break;

        case SystemState::STATE_D3:
            PinConfig::setLED("L_D3", true);
            weichensteuerung.setFahrstrasseD3();
            break;

        case SystemState::STATE_D4:
            PinConfig::setLED("L_D4", true);
            weichensteuerung.setFahrstrasseD4();
            break;

        case SystemState::STATE_UNKNOWN:
            // Keine Aktion erforderlich
            break;

        default:
            // Keine Aktion für unbekannte Zustände
            break;
    }
}
