// src/StateManager.cpp

#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h>

// Konstruktor
StateManager::StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung)
    : weichensteuerung(weichensteuerung), haltepunktsteuerung(haltepunktsteuerung), fahrstrasseAktiv(false) { 
        // Initialisierung der Mitgliedsvariablen
    }

// Setter für den Zustand
void StateManager::setState(SystemState newState) {
    setFullState(newState); // Rufen Sie die vollständige Zustandsänderung auf
}

// Vollständige Status-Umsetzung bei Zustandwechsel
void StateManager::setFullState(SystemState newState) {
    // Zuerst alle Status-LEDs ausschalten
    PinConfig::setLED("L_C", false);   // Schalten Sie die LED für Grundzustand aus
    PinConfig::setLED("L_D", false);   // Schalten Sie die LED für Betriebszustand aus
    PinConfig::setLED("L_D1", false);  // Schalten Sie die LED für Fahrstrasse D1 aus
    PinConfig::setLED("L_D2", false);  // Schalten Sie die LED für Fahrstrasse D2 aus
    PinConfig::setLED("L_D3", false);  // Schalten Sie die LED für Fahrstrasse D3 aus
    PinConfig::setLED("L_D4", false);  // Schalten Sie die LED für Fahrstrasse D4 aus

    // Hauptrelais gemäß Matrix 3.1 schalten
    switch (newState) {
        case SystemState::STATE_C:
            // Grundzustand: beide Relais aus
            digitalWrite(8, LOW);  // Setzen Sie RL1 (GP8) auf LOW (ausgeschaltet)
            digitalWrite(9, LOW);  // Setzen Sie RL2 (GP9) auf LOW (ausgeschaltet)
            PinConfig::setLED("L_C", true); // Schalten Sie die LED für Grundzustand ein
            weichensteuerung.setStateC(); // Setzen Sie die Weichen in den Grundzustand C
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C); // Aktualisieren Sie die Haltepunkte für Zustand C
            Serial.println(F("[StateManager] Grundzustand (C) aktiviert")); // Debug-Ausgabe
            fahrstrasseAktiv = false; // Deaktivieren Sie die Fahrstrasse
            break;

        case SystemState::STATE_D:
            // Betriebszustand: beide Relais an
            digitalWrite(8, HIGH);   // Setzen Sie RL1 (GP8) auf HIGH (eingeschaltet)
            digitalWrite(9, HIGH);   // Setzen Sie RL2 (GP9) auf HIGH (eingeschaltet)
            PinConfig::setLED("L_D", true); // Schalten Sie die LED für Betriebszustand ein
            weichensteuerung.setStateD(); // Setzen Sie die Weichen in den Betriebszustand D
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D); // Aktualisieren Sie die Haltepunkte für Zustand D
            Serial.println(F("[StateManager] Betriebszustand (D) aktiviert")); // Debug-Ausgabe
            fahrstrasseAktiv = false; // Deaktivieren Sie die Fahrstrasse
            break;

        case SystemState::STATE_D1:
        case SystemState::STATE_D2:
        case SystemState::STATE_D3:
        case SystemState::STATE_D4:
            // Bei allen Fahrstraßen: RL1 an, RL2 aus
            digitalWrite(8, HIGH);   // Setzen Sie RL1 (GP8) auf HIGH (eingeschaltet)
            digitalWrite(9, LOW);    // Setzen Sie RL2 (GP9) auf LOW (ausgeschaltet)

            // Entsprechende LED einschalten und Fahrstraße aktivieren
            if(newState == SystemState::STATE_D1) {
                PinConfig::setLED("L_D1", true); // Schalten Sie die LED für Fahrstrasse D1 ein
                weichensteuerung.setFahrstrasseD1(); // Aktivieren Sie Fahrstrasse D1
                Serial.println(F("[StateManager] Fahrstraße D1 aktiviert")); // Debug-Ausgabe
            }
            else if(newState == SystemState::STATE_D2) {
                PinConfig::setLED("L_D2", true); // Schalten Sie die LED für Fahrstrasse D2 ein
                weichensteuerung.setFahrstrasseD2(); // Aktivieren Sie Fahrstrasse D2
                Serial.println(F("[StateManager] Fahrstraße D2 aktiviert")); // Debug-Ausgabe
            }
            else if(newState == SystemState::STATE_D3) {
                PinConfig::setLED("L_D3", true); // Schalten Sie die LED für Fahrstrasse D3 ein
                weichensteuerung.setFahrstrasseD3(); // Aktivieren Sie Fahrstrasse D3
                Serial.println(F("[StateManager] Fahrstraße D3 aktiviert")); // Debug-Ausgabe
            }
            else {
                PinConfig::setLED("L_D4", true); // Schalten Sie die LED für Fahrstrasse D4 ein
                weichensteuerung.setFahrstrasseD4(); // Aktivieren Sie Fahrstrasse D4
                Serial.println(F("[StateManager] Fahrstraße D4 aktiviert")); // Debug-Ausgabe
            }

            fahrstrasseAktiv = true; // Aktivieren Sie die Fahrstrasse
            break;

        default:
            Serial.println(F("[StateManager] Unbekannter Zustand")); // Debug-Ausgabe für unbekannten Zustand
            break;
    }
}

// Methoden zur Verwaltung der Fahrstraße-Aktivierung
void StateManager::setFahrstrasseAktiv(bool aktiv) {
    fahrstrasseAktiv = aktiv; // Setzen Sie das Fahrstraßen-Flag auf aktiv oder inaktiv
}

bool StateManager::isFahrstrasseAktiv() const {
    return fahrstrasseAktiv; // Rückgabe des aktuellen Fahrstraßen-Flags
}
