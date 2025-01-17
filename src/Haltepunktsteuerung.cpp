// src/Haltepunktsteuerung.cpp
#include "Haltepunktsteuerung.h"
#include "StateManager.h"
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

// Setzt die Haltepunkte basierend auf dem aktuellen Zustand
void Haltepunktsteuerung::setHaltepunkte(SystemState state) {
    // 0 => STATE_C, 1 => STATE_D
    int idx = (state == SystemState::STATE_C) ? 0 : 1;
    for (int i = 0; i < 11; i++) {
        // L_1A..L_11A sind z.B. Pins 1..11 am Extender 3 (0x22)
        uint8_t ledPin = i + 1; 
        setHaltepunktLED(ledPin, haltepunkteZustaende[idx][i]);
    }
}

// Liest Taster 1A..11A und 1B..11B und schaltet L_1A..L_11A (grün) 
// => T_1B..T_11B (rot) sind von Konsole gesteuert, 
//    wir schalten nur grün ein oder aus basierend auf den Tastern
void Haltepunktsteuerung::processHaltepunkte() {
    // Extender 1 (0x20) -> T_1A..T_11A
    uint16_t ext1_state = readExtender(0x20);
    // Extender 2 (0x21) -> T_1B..T_11B
    uint16_t ext2_state = readExtender(0x21);

    // Grüne Taster A => LED an
    for (int i = 0; i < 11; i++) {
        if (!(ext1_state & (1 << i))) {
            // T_iA gedrückt => grün an
            setHaltepunktLED(i + 1, true);
        }
    }
    // Rote Taster B => grün aus
    for (int i = 0; i < 11; i++) {
        if (!(ext2_state & (1 << i))) {
            // T_iB gedrückt => grün aus
            setHaltepunktLED(i + 1, false);
        }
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
    delay(2); // kleine Pause
}

// Liest 16 Bits vom gewünschten Extender
uint16_t Haltepunktsteuerung::readExtender(uint8_t addr) {
    Wire.requestFrom(addr, (uint8_t)2);
    if (Wire.available() >= 2) {
        uint8_t l = Wire.read();
        uint8_t h = Wire.read();
        return (h << 8) | l;
    }
    return 0xFFFF; // Fehler, alle Bits hochsetzen
}
