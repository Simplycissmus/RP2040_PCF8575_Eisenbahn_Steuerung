// src/Weichensteuerung.cpp
#include "Weichensteuerung.h"
#include "StateManager.h"
#include <Arduino.h>
#include <Wire.h>

// Konstruktor
Weichensteuerung::Weichensteuerung() {
    // Weichen-Status initialisieren
    for (int i = 0; i < 7; i++) {
        weichenStatus[i].schalten = false;
        weichenStatus[i].abzweig = false;
        weichenStatus[i].startTime = 0;
        weichenStatus[i].aktiv = false;
    }
}

// Update: Wird regelmäßig im loop() aufgerufen
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // Prüfen, ob die Impulsdauer abgelaufen ist
            if (currentMillis - weichenStatus[i].startTime >= 1000) {
                uint8_t abzweigPin = 8 + i * 2;
                uint8_t geradeausPin = 9 + i * 2;
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;

                // Relais zurück auf LOW = inaktiv
                digitalWrite(pin, LOW);
                weichenStatus[i].aktiv = false;

                // Debug - AUSKOMMENTIERT FÜR DEN ECHTBETRIEB
                // Serial.print("Weiche ");
                // Serial.print(i + 1);
                // Serial.println(": Impuls beendet (Relais auf LOW).");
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

// Funktion zum Setzen einer Weiche (abzweig = true => ↑)
void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (weichenNr < 1 || weichenNr > 7) return;

    int index = weichenNr - 1;
    if (weichenStatus[index].aktiv) {
        // Debug - AUSKOMMENTIERT FÜR DEN ECHTBETRIEB
        // Serial.print("Weiche ");
        // Serial.print(weichenNr);
        // Serial.println(" ist bereits aktiv.");
        return;
    }

    uint8_t abzweigPin = 8 + index * 2;
    uint8_t geradeausPin = 9 + index * 2;
    uint8_t pin = abzweig ? abzweigPin : geradeausPin;

    // Relais-Impuls starten (HIGH)
    digitalWrite(pin, HIGH);  // Aktivieren mit HIGH
    weichenStatus[index].schalten = true;
    weichenStatus[index].abzweig = abzweig;
    weichenStatus[index].startTime = millis();
    weichenStatus[index].aktiv = true;

    // Debug - AUSKOMMENTIERT FÜR DEN ECHTBETRIEB
    // Serial.print("Weiche ");
    // Serial.print(weichenNr);
    // Serial.print(" geschaltet auf ");
    // Serial.println(abzweig ? "Abzweig (HIGH)" : "Geradeaus (HIGH)");
}

// Fahrstrasse setzen => Weichen gemäß Matrix
void Weichensteuerung::setFahrstrasse(SystemState fahrstrasse) {
    // Hier setzt du die Weichen basierend auf der gewünschten Fahrstrasse
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            setWeiche(1, true);    // W1↑
            setWeiche(2, false);   // W2→
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, true);    // W6↑
            setWeiche(7, false);   // W7→
            break;

        case SystemState::STATE_D2:
            setWeiche(1, true);    // W1↑
            setWeiche(2, true);    // W2↑
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, true);    // W6↑
            setWeiche(7, false);   // W7→
            break;

        case SystemState::STATE_D3:
            setWeiche(1, true);    // W1↑
            setWeiche(2, false);   // W2→
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, false);   // W6→
            setWeiche(7, false);   // W7→
            break;

        case SystemState::STATE_D4:
            setWeiche(1, true);    // W1↑
            setWeiche(2, false);   // W2→
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, false);   // W6→
            setWeiche(7, true);    // W7↑
            break;

        default:
            break;
    }
}
