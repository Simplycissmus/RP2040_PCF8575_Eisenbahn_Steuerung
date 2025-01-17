// src/StateManager.cpp

#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h> // Für Serial-Ausgaben

// Konstruktor
StateManager::StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung)
    : weichensteuerung(weichensteuerung), haltepunktsteuerung(haltepunktsteuerung),
      fahrstrasseAktiv(false) {}

// Setter für den Zustand
void StateManager::setState(SystemState newState) {
    setFullState(newState);
}

// Setter für das Fahrstraße-Aktivierungsflag
void StateManager::setFahrstrasseAktiv(bool aktiv) {
    fahrstrasseAktiv = aktiv;
}

// Getter für das Fahrstraße-Aktivierungsflag
bool StateManager::isFahrstrasseAktiv() const {
    return fahrstrasseAktiv;
}

// Vollständige Status-Umsetzung bei Zustandwechsel oder Aktion
void StateManager::setFullState(SystemState newState) {
    // Nur bestimmte SystemStates beeinflussen die Status-LEDs
    bool affectsStatusLEDs = (newState == SystemState::STATE_C || newState == SystemState::STATE_D);

    if (affectsStatusLEDs) {
        // Alle relevanten LEDs ausschalten
        PinConfig::setLED("L_C",  false);
        PinConfig::setLED("L_D",  false);
    }

    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setLED("L_C", true); // LED C an
            weichensteuerung.setStateC();   // Weichen gemäß Schema C schalten
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C); // Haltepunkte auf C setzen
            Serial.println(F("[SystemState] Weichen durch Button C geschaltet."));
            break;

        case SystemState::STATE_D:
            PinConfig::setLED("L_D", true); // LED D an
            weichensteuerung.setStateD();   // Weichen gemäß Schema D schalten
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D); // Haltepunkte auf D setzen
            Serial.println(F("[SystemState] Weichen durch Button D geschaltet."));
            break;

        case SystemState::STATE_D1:
            PinConfig::setLED("L_D1", true);
            weichensteuerung.setFahrstrasseD1();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D1); // Optional: Haltepunkte für Fahrstraße D1
            Serial.println(F("[SystemState] Fahrstraße D1 aktiviert."));
            break;

        case SystemState::STATE_D2:
            PinConfig::setLED("L_D2", true);
            weichensteuerung.setFahrstrasseD2();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D2); // Optional: Haltepunkte für Fahrstraße D2
            Serial.println(F("[SystemState] Fahrstraße D2 aktiviert."));
            break;

        case SystemState::STATE_D3:
            PinConfig::setLED("L_D3", true);
            weichensteuerung.setFahrstrasseD3();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D3); // Optional: Haltepunkte für Fahrstraße D3
            Serial.println(F("[SystemState] Fahrstraße D3 aktiviert."));
            break;

        case SystemState::STATE_D4:
            PinConfig::setLED("L_D4", true);
            weichensteuerung.setFahrstrasseD4();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D4); // Optional: Haltepunkte für Fahrstraße D4
            Serial.println(F("[SystemState] Fahrstraße D4 aktiviert."));
            break;

        case SystemState::STATE_UNKNOWN:
            // Keine Aktion erforderlich
            break;

        default:
            // Keine Aktion für unbekannte Zustände
            break;
    }
}
