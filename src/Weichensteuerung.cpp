// src/Weichensteuerung.cpp
#include "Weichensteuerung.h"
#include "PinConfig.h"
#include <Arduino.h>

// Konstruktor
Weichensteuerung::Weichensteuerung() : logIndex(0) {
    // Weichen-Status initialisieren
    for (int i = 0; i < 7; i++) {
        weichenStatus[i].schalten = false;
        weichenStatus[i].abzweig = false;
        weichenStatus[i].startTime = 0;
        weichenStatus[i].aktiv = false;
        weichenStatus[i].currentDirection = false;
    }
    // Initialize switchedPinLog
    for(int i = 0; i < MAX_LOG_SIZE; i++) {
        switchedPinLog[i] = "";
    }
}

// Update-Methode: Wird regelmäßig im loop() aufgerufen
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // Prüfen, ob die Impulsdauer abgelaufen ist
            if (currentMillis - weichenStatus[i].startTime >= 1000) { // 1 Sekunde
                uint8_t abzweigPin = 10 + i * 2;    // GP10, GP12, ..., GP22
                uint8_t geradeausPin = 11 + i * 2; // GP11, GP13, ..., GP23
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;

                // Relais zurück auf LOW = inaktiv
                digitalWrite(pin, LOW);
                weichenStatus[i].aktiv = false;

                Serial.print(F("[Weiche "));
                Serial.print(i + 1);
                Serial.println(F("] Impuls beendet"));
            }
        }
    }
}

// Funktion zum Setzen einer Weiche
void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (weichenNr < 1 || weichenNr > 7) return;

    int index = weichenNr - 1;
    uint8_t abzweigPin = 10 + index * 2;    // GP10, GP12, ..., GP22
    uint8_t geradeausPin = 11 + index * 2; // GP11, GP13, ..., GP23
    uint8_t pin = abzweig ? abzweigPin : geradeausPin;

    // Immer schalten, unabhängig vom aktuellen Status
    digitalWrite(pin, HIGH);  // Aktivieren mit HIGH
    weichenStatus[index].schalten = true;
    weichenStatus[index].abzweig = abzweig;
    weichenStatus[index].startTime = millis();
    weichenStatus[index].aktiv = true;

    // Log the switched pin
    String pinNameStr = "R_W" + String(weichenNr) + (abzweig ? "↑" : "→");
    logSwitchedPin(pinNameStr.c_str());

    Serial.print(F("[Weiche "));
    Serial.print(weichenNr);
    Serial.print(F("] Geschaltet auf "));
    Serial.println(abzweig ? F("Abzweig") : F("Geradeaus"));
}

// Grundzustand (C) gemäß Matrix 3.3
void Weichensteuerung::setStateC() {
    Serial.println(F("[Weichensteuerung] Setze Grundzustand C"));
    setWeiche(1, false);  // W1→
    setWeiche(2, false);  // W2→
    setWeiche(3, false);  // W3→
    setWeiche(4, false);  // W4→
    setWeiche(5, false);  // W5→
    setWeiche(6, true);   // W6↑
    setWeiche(7, false);  // W7→
}

// Betriebszustand (D) gemäß Matrix 3.3
void Weichensteuerung::setStateD() {
    Serial.println(F("[Weichensteuerung] Setze Betriebszustand D"));
    setWeiche(1, true);   // W1↑
    setWeiche(2, false);  // W2→
    setWeiche(3, false);  // W3→
    setWeiche(4, true);   // W4↑
    setWeiche(5, false);  // W5→
    setWeiche(6, true);   // W6↑
    setWeiche(7, false);  // W7→
}

// Fahrstraßen gemäß Matrix 3.3
void Weichensteuerung::setFahrstrasseD1() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D1"));
    setWeiche(1, true);   // W1↑
    setWeiche(2, false);  // W2→
    setWeiche(3, false);  // W3→
    setWeiche(4, true);   // W4↑
    setWeiche(5, false);  // W5→
    setWeiche(6, true);   // W6↑
    setWeiche(7, false);  // W7→
}

void Weichensteuerung::setFahrstrasseD2() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D2"));
    setWeiche(1, true);   // W1↑
    setWeiche(2, true);   // W2↑
    setWeiche(3, false);  // W3→
    setWeiche(4, true);   // W4↑
    setWeiche(5, false);  // W5→
    setWeiche(6, true);   // W6↑
    setWeiche(7, false);  // W7→
}

void Weichensteuerung::setFahrstrasseD3() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D3"));
    setWeiche(1, true);   // W1↑
    setWeiche(2, false);  // W2→
    setWeiche(3, false);  // W3→
    setWeiche(4, true);   // W4↑
    setWeiche(5, false);  // W5→
    setWeiche(6, false);  // W6→
    setWeiche(7, false);  // W7→
}

void Weichensteuerung::setFahrstrasseD4() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D4"));
    setWeiche(1, true);   // W1↑
    setWeiche(2, false);  // W2→
    setWeiche(3, false);  // W3→
    setWeiche(4, true);   // W4↑
    setWeiche(5, false);  // W5→
    setWeiche(6, false);  // W6→
    setWeiche(7, true);   // W7↑
}

// Logging-Funktionen für Debug-Zwecke
void Weichensteuerung::logSwitchedPin(const char* pinName) {
    if (logIndex < MAX_LOG_SIZE) {
        switchedPinLog[logIndex++] = String(pinName);
    } else {
        // Verschiebe das Array nach links
        for(int i = 1; i < MAX_LOG_SIZE; i++) {
            switchedPinLog[i-1] = switchedPinLog[i];
        }
        switchedPinLog[MAX_LOG_SIZE-1] = String(pinName);
    }
}

void Weichensteuerung::getLastSwitchedPins(String& output) const {
    output = F("[Weichen] Letzte geschaltete Pins: ");
    for(int i = 0; i < MAX_LOG_SIZE; i++) {
        if(switchedPinLog[i].length() > 0) {
            output += switchedPinLog[i] + ", ";
        }
    }
    // Entferne das letzte Komma und Leerzeichen
    if(output.endsWith(", ")) {
        output.remove(output.length()-2);
    }
}
