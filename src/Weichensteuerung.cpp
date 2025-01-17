// src/Weichensteuerung.cpp
#include "Weichensteuerung.h"
#include "StateManager.h" // Für die Definition von SystemState
#include <Arduino.h>
#include <Wire.h>

// Konstruktor
Weichensteuerung::Weichensteuerung() {
    // Initialisiere den Status jeder Weiche
    for (int i = 0; i < 7; i++) {
        weichenStatus[i].schalten = false;
        weichenStatus[i].abzweig = false;
        weichenStatus[i].startTime = 0;
        weichenStatus[i].aktiv = false;
    }
}

// Update-Funktion, die regelmäßig im Hauptloop aufgerufen wird
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // Prüfen, ob der Schaltimpuls beendet werden soll
            if (currentMillis - weichenStatus[i].startTime >= 1000) { // 1 Sekunde Impuls
                uint8_t abzweigPin = 8 + i * 2;
                uint8_t geradeausPin = 9 + i * 2;
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;
                digitalWrite(pin, HIGH); // Impuls beenden
                weichenStatus[i].aktiv = false;

                // Debug-Ausgabe
                Serial.print("Weiche ");
                Serial.print(i + 1);
                Serial.println(": Impuls beendet");
            }
        }
    }
}

// Setze Fahrstrasse D1
void Weichensteuerung::setFahrstrasseD1() {
    setFahrstrasse(SystemState::STATE_D1);
}

// Setze Fahrstrasse D2
void Weichensteuerung::setFahrstrasseD2() {
    setFahrstrasse(SystemState::STATE_D2);
}

// Setze Fahrstrasse D3
void Weichensteuerung::setFahrstrasseD3() {
    setFahrstrasse(SystemState::STATE_D3);
}

// Setze Fahrstrasse D4
void Weichensteuerung::setFahrstrasseD4() {
    setFahrstrasse(SystemState::STATE_D4);
}

// Funktion zum Setzen einer Weiche
void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (weichenNr < 1 || weichenNr > 7) return; // Ungültige Weichen-Nummer

    int index = weichenNr - 1;
    if (weichenStatus[index].aktiv) {
        Serial.print("Weiche ");
        Serial.print(weichenNr);
        Serial.println(" ist bereits aktiv.");
        return; // Weiche ist bereits aktiv
    }

    uint8_t abzweigPin = 8 + index * 2;
    uint8_t geradeausPin = 9 + index * 2;
    uint8_t pin = abzweig ? abzweigPin : geradeausPin;

    digitalWrite(pin, LOW);     // Impuls starten
    weichenStatus[index].schalten = true;
    weichenStatus[index].abzweig = abzweig;
    weichenStatus[index].startTime = millis();
    weichenStatus[index].aktiv = true;

    // Debug-Ausgabe
    Serial.print("Weiche ");
    Serial.print(weichenNr);
    Serial.print(" geschaltet auf ");
    Serial.println(abzweig ? "Abzweig" : "Geradeaus");
}

// Funktion zum Setzen der Fahrstrasse
void Weichensteuerung::setFahrstrasse(SystemState fahrstrasse) {
    // Aktivieren der gewählten Fahrstrasse-LED
    uint16_t currentState = 0xFFFF; // Alle LEDs aus
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            currentState &= ~(1 << (12 - 1)); // LED D1 an (Pin 12 am Extender)
            break;
        case SystemState::STATE_D2:
            currentState &= ~(1 << (13 - 1)); // LED D2 an (Pin 13 am Extender)
            break;
        case SystemState::STATE_D3:
            currentState &= ~(1 << (14 - 1)); // LED D3 an (Pin 14 am Extender)
            break;
        case SystemState::STATE_D4:
            currentState &= ~(1 << (15 - 1)); // LED D4 an (Pin 15 am Extender)
            break;
        default:
            return;
    }

    // Schreibe den neuen Zustand zum Extender 3 (0x22)
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(currentState));
    Wire.write(highByte(currentState));
    Wire.endTransmission();

    // Weichen gemäß Fahrstrasse setzen
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            setWeiche(1, true);  // W1↑
            setWeiche(2, false); // W2→
            setWeiche(3, false); // W3→
            setWeiche(4, true);  // W4↑
            setWeiche(5, false); // W5→
            setWeiche(6, true);  // W6↑
            setWeiche(7, false); // W7→
            break;

        case SystemState::STATE_D2:
            setWeiche(1, true);  // W1↑
            setWeiche(2, true);  // W2↑
            setWeiche(3, false); // W3→
            setWeiche(4, true);  // W4↑
            setWeiche(5, false); // W5→
            setWeiche(6, true);  // W6↑
            setWeiche(7, false); // W7→
            break;

        case SystemState::STATE_D3:
            setWeiche(1, true);  // W1↑
            setWeiche(2, false); // W2→
            setWeiche(3, false); // W3→
            setWeiche(4, true);  // W4↑
            setWeiche(5, false); // W5→
            setWeiche(6, false); // W6→
            setWeiche(7, false); // W7→
            break;

        case SystemState::STATE_D4:
            setWeiche(1, true);  // W1↑
            setWeiche(2, false); // W2→
            setWeiche(3, false); // W3→
            setWeiche(4, true);  // W4↑
            setWeiche(5, false); // W5→
            setWeiche(6, false); // W6→
            setWeiche(7, true);  // W7↑
            break;
    }
}