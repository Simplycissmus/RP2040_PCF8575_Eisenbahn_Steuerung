// src/Haltepunktsteuerung.cpp

#include "Haltepunktsteuerung.h"
#include "SystemState.h"
#include <Wire.h>
#include <Arduino.h>

// Dieses Array definiert die grünen LEDs der Haltepunkte für STATE_C bzw. STATE_D.
// Index 0 = STATE_C, Index 1 = STATE_D
bool Haltepunktsteuerung::haltepunkteZustaende[2][11] = {
    // 11 Werte: L_1A..L_11A => true=LED an (LOW), false=LED aus (HIGH)
    // C-Zustand
    { true,  false, false, false, false, true,  true,  false, false, false, true },
    // D-Zustand
    { false, true,  false, false, false, true,  false, false, false, false, true }
};

Haltepunktsteuerung::Haltepunktsteuerung() {}

void Haltepunktsteuerung::setHaltepunkte(SystemState state) {
    // 0 => STATE_C, 1 => STATE_D
    int idx = (state == SystemState::STATE_C) ? 0 : 1;
    for (int i = 0; i < 11; i++) {
        uint8_t ledPin = i + 1;
        setHaltepunktLED(ledPin, haltepunkteZustaende[idx][i]);
    }
}

// Setzt eine Haltepunkt-LED (active LOW)
void Haltepunktsteuerung::setHaltepunktLED(uint8_t pin, bool aktiv) {
    // Lese aktuellen Zustand am Extender 3 (0x22)
    uint16_t state = readExtender(0x22);
    if (aktiv) {
        state &= ~(1 << (pin - 1)); // LOW => LED an
    } else {
        state |= (1 << (pin - 1));  // HIGH => LED aus
    }
    // Schreibe zurück
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(state));
    Wire.write(highByte(state));
    Wire.endTransmission();
}

uint16_t Haltepunktsteuerung::readExtender(uint8_t addr) {
    Wire.requestFrom(addr, (uint8_t)2);
    if (Wire.available() >= 2) {
        uint8_t l = Wire.read();
        uint8_t h = Wire.read();
        return (h << 8) | l;
    }
    return 0xEEEE; // Fehler, eindeutigen Wert zurückgeben
}

// Neue Methode zur Rückgabe des Haltepunkts-Status
String Haltepunktsteuerung::getHaltepunktStatus() const {
    String status = "Haltepunkt Status: ";
    for(int i = 0; i < 11; i++) {
        // Lesen Sie den aktuellen Zustand der Haltepunkte A und B
        bool aktivA = haltepunkteZustaende[0][i];
        bool aktivB = haltepunkteZustaende[1][i];
        status += "T_" + String(i+1) + "A: " + String(aktivA ? "ON" : "OFF") + ", ";
        status += "T_" + String(i+1) + "B: " + String(aktivB ? "ON" : "OFF") + "; ";
    }
    return status;
}
