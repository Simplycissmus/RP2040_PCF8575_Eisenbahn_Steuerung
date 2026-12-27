// Each route reloads its stop preset, including D1 through D4.
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h>

StateManager::StateManager(Weichensteuerung& w, Haltepunktsteuerung& h)
    : weichensteuerung(w), haltepunktsteuerung(h),
      fahrstrasseAktiv(false), currentState(SystemState::STATE_UNKNOWN) {}

void StateManager::setState(SystemState newState) {
    setFullState(newState);
}

void StateManager::setFullState(SystemState newState) {
    // Step 1 — turn all status LEDs off.
    PinConfig::setLED("L_C",  false);
    PinConfig::setLED("L_D",  false);
    PinConfig::setLED("L_D1", false);
    PinConfig::setLED("L_D2", false);
    PinConfig::setLED("L_D3", false);
    PinConfig::setLED("L_D4", false);

    // Step 2 — set RL1/RL2 + LEDs + delegate to subsystems per Matrix 3.x.
    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setOutput("RL1", false);
            PinConfig::setOutput("RL2", false);
            PinConfig::setLED("L_C", true);
            weichensteuerung.setStateC();
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
            Serial.println(F("[StateManager] Grundzustand (C) aktiviert"));
            fahrstrasseAktiv = false;
            break;

        case SystemState::STATE_D:
            PinConfig::setOutput("RL1", true);
            PinConfig::setOutput("RL2", true);
            PinConfig::setLED("L_D", true);
            weichensteuerung.setStateD();
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D);
            Serial.println(F("[StateManager] Betriebszustand (D) aktiviert"));
            fahrstrasseAktiv = false;
            break;

        case SystemState::STATE_D1:
        case SystemState::STATE_D2:
        case SystemState::STATE_D3:
        case SystemState::STATE_D4:
            PinConfig::setOutput("RL1", true);
            PinConfig::setOutput("RL2", false);

            if (newState == SystemState::STATE_D1) {
                PinConfig::setLED("L_D1", true);
                weichensteuerung.setFahrstrasseD1();
                Serial.println(F("[StateManager] Fahrstraße D1 aktiviert"));
            } else if (newState == SystemState::STATE_D2) {
                PinConfig::setLED("L_D2", true);
                weichensteuerung.setFahrstrasseD2();
                Serial.println(F("[StateManager] Fahrstraße D2 aktiviert"));
            } else if (newState == SystemState::STATE_D3) {
                PinConfig::setLED("L_D3", true);
                weichensteuerung.setFahrstrasseD3();
                Serial.println(F("[StateManager] Fahrstraße D3 aktiviert"));
            } else {
                PinConfig::setLED("L_D4", true);
                weichensteuerung.setFahrstrasseD4();
                Serial.println(F("[StateManager] Fahrstraße D4 aktiviert"));
            }

            // V1 audit P14 fix: HP-LEDs back to D pattern even on D1..D4.
            haltepunktsteuerung.setHaltepunkte(newState);

            fahrstrasseAktiv = true;
            break;

        default:
            Serial.println(F("[StateManager] Unbekannter Zustand"));
            return;
    }

    currentState = newState;
}

void StateManager::setFahrstrasseAktiv(bool aktiv) { fahrstrasseAktiv = aktiv; }
bool StateManager::isFahrstrasseAktiv() const { return fahrstrasseAktiv; }
