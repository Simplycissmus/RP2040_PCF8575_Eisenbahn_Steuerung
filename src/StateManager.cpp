// src/StateManager.cpp

#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h>

// Konstruktor
StateManager::StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung)
    : weichensteuerung(weichensteuerung), haltepunktsteuerung(haltepunktsteuerung), fahrstrasseAktiv(false) {}

// Setter für den Zustand
void StateManager::setState(SystemState newState) {
    setFullState(newState);
}

// Vollständige Status-Umsetzung bei Zustandwechsel
void StateManager::setFullState(SystemState newState) {
    // Zuerst alle Status-LEDs ausschalten
    PinConfig::setLED("L_C", false);
    PinConfig::setLED("L_D", false);
    PinConfig::setLED("L_D1", false);
    PinConfig::setLED("L_D2", false);
    PinConfig::setLED("L_D3", false);
    PinConfig::setLED("L_D4", false);

    // Hauptrelais gemäß Matrix 3.1 schalten
    switch (newState) {
        case SystemState::STATE_C:
            // Grundzustand: beide Relais aus
            digitalWrite(8, HIGH);  // RL1 aus (GP8)
            digitalWrite(9, HIGH);  // RL2 aus (GP9)
            PinConfig::setLED("L_C", true);
            weichensteuerung.setStateC();
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
            Serial.println(F("[StateManager] Grundzustand (C) aktiviert"));
            fahrstrasseAktiv = false;
            break;

        case SystemState::STATE_D:
            // Betriebszustand: beide Relais an
            digitalWrite(8, LOW);   // RL1 an (GP8)
            digitalWrite(9, LOW);   // RL2 an (GP9)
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
            // Bei allen Fahrstraßen: RL1 an, RL2 aus
            digitalWrite(8, LOW);   // RL1 an (GP8)
            digitalWrite(9, HIGH);  // RL2 aus (GP9)

            // Entsprechende LED einschalten und Fahrstraße aktivieren
            if(newState == SystemState::STATE_D1) {
                PinConfig::setLED("L_D1", true);
                weichensteuerung.setFahrstrasseD1();
                Serial.println(F("[StateManager] Fahrstraße D1 aktiviert"));
            } else if(newState == SystemState::STATE_D2) {
                PinConfig::setLED("L_D2", true);
                weichensteuerung.setFahrstrasseD2();
                Serial.println(F("[StateManager] Fahrstraße D2 aktiviert"));
            } else if(newState == SystemState::STATE_D3) {
                PinConfig::setLED("L_D3", true);
                weichensteuerung.setFahrstrasseD3();
                Serial.println(F("[StateManager] Fahrstraße D3 aktiviert"));
            } else {
                PinConfig::setLED("L_D4", true);
                weichensteuerung.setFahrstrasseD4();
                Serial.println(F("[StateManager] Fahrstraße D4 aktiviert"));
            }

            fahrstrasseAktiv = true;
            break;

        default:
            Serial.println(F("[StateManager] Unbekannter Zustand"));
            break;
    }
}

// Methoden zur Verwaltung der Fahrstraße-Aktivierung
void StateManager::setFahrstrasseAktiv(bool aktiv) {
    fahrstrasseAktiv = aktiv;
}

bool StateManager::isFahrstrasseAktiv() const {
    return fahrstrasseAktiv;
}
