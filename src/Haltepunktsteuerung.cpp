// src/Haltepunktsteuerung.cpp
#include "Haltepunktsteuerung.h"
#include "StateManager.h" // Für die Definition von SystemState
#include <Wire.h>
#include <string.h>

// Externe Instanz von StateManager
extern StateManager stateManager;

// Konstruktor
Haltepunktsteuerung::Haltepunktsteuerung() {}

// Zustände für die Haltepunkte (Grüne LEDs)
// {1A, 2A, 3A, 4A, 5A, 6A, 7A, 8A, 9A, 10A, 11A}
bool Haltepunktsteuerung::haltepunkteZustaende[2][11] = {
    { true, false, false, false, false, true, true, false, false, false, true }, // Zustand C
    { false, true, false, false, false, true, false, false, false, false, true }  // Zustand D
};

// Setze Haltepunkte für Zustand C oder D
void Haltepunktsteuerung::setHaltepunkte(SystemState state) {
    int stateIndex = (state == SystemState::STATE_C) ? 0 : 1;
    for (int i = 0; i < 11; i++) {
        uint8_t ledPin = i + 1; // L_1A bis L_11A sind Pins 1 bis 11 am Extender 3 (0x22)
        setHaltepunktLED(ledPin, haltepunkteZustaende[stateIndex][i]);
    }
}

// Prozessiere Haltepunkte basierend auf Tastereingaben
void Haltepunktsteuerung::processHaltepunkte() {
    // Lesen Sie die Taster von Extender 1 (grün)
    Wire.requestFrom(0x20, (uint8_t)2);
    uint16_t ext1_state = 0xFFFF;
    if (Wire.available() >= 2) {
        ext1_state = Wire.read() | (Wire.read() << 8);
    }

    // Nur im Betriebszustand aktiv
    if (stateManager.getCurrentState() != SystemState::STATE_D) {
        return;
    }

    for (int i = 0; i < 11; i++) {
        // Überprüfen der grünen Taster (Extender 1)
        if (!(ext1_state & (1 << i))) { // Taster gedrückt (Bit i)
            uint8_t ledPin = i + 1; // L_1A bis L_11A sind Pins 1 bis 11 am Extender 3 (0x22)
            setHaltepunktLED(ledPin, true);
        }
    }
    // Rote Taster (Extender 2) werden nicht mehr hier verarbeitet, da sie laut
    // Dokumentation von der Konsole gesteuert werden.
}

// Funktion zum Setzen einer Haltepunkt-LED
void Haltepunktsteuerung::setHaltepunktLED(uint8_t pin, bool aktiv) {
    // Aktiv LOW - LED an
    // Aktiv HIGH - LED aus

    // Lesen des aktuellen Zustands des Extenders 3 (0x22)
    Wire.requestFrom(0x22, (uint8_t)2);
    uint16_t ext3_state = 0xFFFF;
    if (Wire.available() >= 2) {
        ext3_state = Wire.read() | (Wire.read() << 8);
    }

    if (aktiv) {
        ext3_state &= ~(1 << (pin - 1)); // Setze Bit auf LOW
    } else {
        ext3_state |= (1 << (pin - 1));  // Setze Bit auf HIGH
    }

    // Schreiben des neuen Zustands zurück zum Extender 3 (0x22)
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(ext3_state));
    Wire.write(highByte(ext3_state));
    Wire.endTransmission();
}