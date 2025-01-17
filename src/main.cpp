#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"  // Wichtig: Die existierende Pin-Konfiguration einbinden

// I2C-Adressen der PCF8575 Expander
#define PCF8575_ADDR_0x20 0x20  // Input Haltepunkte "grün"
#define PCF8575_ADDR_0x21 0x21  // Input Haltepunkte "rot"
#define PCF8575_ADDR_0x22 0x22  // Output LEDs

// Speicherung der Expander-Zustände
uint16_t pcf8575_0x20_state = 0xFFFF;  // Alle Bits HIGH
uint16_t pcf8575_0x21_state = 0xFFFF;  // Alle Bits HIGH
uint16_t pcf8575_0x22_state = 0xFFFF;  // Alle LEDs aus (HIGH)

// Systemzustand
enum SystemState {
    STATE_C,    // Grundzustand
    STATE_D,    // Betriebszustand
    STATE_D1,   // Fahrstrasse 1
    STATE_D2,   // Fahrstrasse 2
    STATE_D3,   // Fahrstrasse 3
    STATE_D4    // Fahrstrasse 4
};

SystemState currentState = STATE_C;

// Haltepunkt-Zustände für C und D gemäß Matrix 3.4
// Index 0-10 entspricht Haltepunkte 1-11
const bool haltepunkteC_gruen[] = {
    true,   // 1A
    false,  // 2A
    false,  // 3A
    false,  // 4A
    false,  // 5A
    true,   // 6A
    true,   // 7A
    false,  // 8A
    false,  // 9A
    false,  // 10A
    true    // 11A
};

const bool haltepunkteD_gruen[] = {
    false,  // 1A
    true,   // 2A
    false,  // 3A
    false,  // 4A
    false,  // 5A
    true,   // 6A
    false,  // 7A
    false,  // 8A
    false,  // 9A
    false,  // 10A
    true    // 11A
};

// Hardware-Funktionen
void writePCF8575(uint8_t addr, uint16_t data) {
    Wire.beginTransmission(addr);
    Wire.write(lowByte(data));
    Wire.write(highByte(data));
    Wire.endTransmission();
}

uint16_t readPCF8575(uint8_t addr) {
    Wire.requestFrom(addr, (uint8_t)2);
    uint16_t data = 0xFFFF;  // Default alle HIGH
    if (Wire.available() >= 2) {
        uint8_t low = Wire.read();
        uint8_t high = Wire.read();
        data = (high << 8) | low;
    }
    return data;
}

// Setzt die Haltepunkte für Zustand C
void setHaltepunkteC() {
    // Setze pcf8575_0x22_state für Haltepunkte (Pins 1-11)
    for (int i = 0; i < 11; i++) {
        if (haltepunkteC_gruen[i]) {
            // Aktiv LOW - Setze Bit auf 0 für LED an
            pcf8575_0x22_state &= ~(1 << (i + 1));
        } else {
            // Setze Bit auf 1 für LED aus
            pcf8575_0x22_state |= (1 << (i + 1));
        }
    }
    writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
}

// Setzt die Haltepunkte für Zustand D
void setHaltepunkteD() {
    // Setze pcf8575_0x22_state für Haltepunkte (Pins 1-11)
    for (int i = 0; i < 11; i++) {
        if (haltepunkteD_gruen[i]) {
            // Aktiv LOW - Setze Bit auf 0 für LED an
            pcf8575_0x22_state &= ~(1 << (i + 1));
        } else {
            // Setze Bit auf 1 für LED aus
            pcf8575_0x22_state |= (1 << (i + 1));
        }
    }
    writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
}

// Verarbeitet die Haltepunkt-Taster
void processHaltepunkte(uint16_t ext1_state, uint16_t ext2_state) {
    // Nur im D-Zustand aktiv
    if (currentState != STATE_D) return;
    
    // Verarbeite Haltepunkte 1-11
    for (int i = 1; i <= 11; i++) {
        // Prüfe grünen Taster (Extender 1)
        if (!(ext1_state & (1 << i))) {  // Taster gedrückt (aktiv LOW)
            // Setze entsprechende LED auf grün
            pcf8575_0x22_state &= ~(1 << i);  // LED an (aktiv LOW)
            writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
        }
        
        // Prüfe roten Taster (Extender 2)
        if (!(ext2_state & (1 << i))) {  // Taster gedrückt (aktiv LOW)
            // Setze entsprechende LED auf aus (rot wird von Konsole gesteuert)
            pcf8575_0x22_state |= (1 << i);  // LED aus
            writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
        }
    }
}

// Setzt eine Weiche mit Impuls
void setWeiche(uint8_t weichenNr, bool abzweig) {
    uint8_t pin = 10 + (weichenNr - 1) * 2;  // Basis-Pin für Weiche
    if (!abzweig) pin++;  // Für Geradeaus nächsten Pin nehmen
    
    digitalWrite(pin, LOW);   // Impuls start
    delay(1000);             // 1 Sekunde Impuls
    digitalWrite(pin, HIGH);  // Impuls ende
}

// Setzt die Weichen für eine Fahrstrasse
void setFahrstrasse(SystemState fahrstrasse) {
    // Zuerst LED für Fahrstrasse setzen
    uint8_t ledBit = 12;  // Start-Bit für Fahrstrassen-LEDs
    switch(fahrstrasse) {
        case STATE_D1: ledBit = 12; break;
        case STATE_D2: ledBit = 13; break;
        case STATE_D3: ledBit = 14; break;
        case STATE_D4: ledBit = 15; break;
        default: return;
    }
    
    // LED einschalten (aktiv LOW)
    pcf8575_0x22_state &= ~(1 << ledBit);
    writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
    
    // Weichen gemäß Matrix stellen
    switch(fahrstrasse) {
        case STATE_D1:
            setWeiche(1, true);   // W1↑
            setWeiche(2, false);  // W2→
            setWeiche(3, false);  // W3→
            setWeiche(4, true);   // W4↑
            setWeiche(5, false);  // W5→
            setWeiche(6, true);   // W6↑
            setWeiche(7, false);  // W7→
            break;
            
        case STATE_D2:
            setWeiche(1, true);   // W1↑
            setWeiche(2, true);   // W2↑
            setWeiche(3, false);  // W3→
            setWeiche(4, true);   // W4↑
            setWeiche(5, false);  // W5→
            setWeiche(6, true);   // W6↑
            setWeiche(7, false);  // W7→
            break;
            
        case STATE_D3:
            setWeiche(1, true);   // W1↑
            setWeiche(2, false);  // W2→
            setWeiche(3, false);  // W3→
            setWeiche(4, true);   // W4↑
            setWeiche(5, false);  // W5→
            setWeiche(6, false);  // W6→
            setWeiche(7, false);  // W7→
            break;
            
        case STATE_D4:
            setWeiche(1, true);   // W1↑
            setWeiche(2, false);  // W2→
            setWeiche(3, false);  // W3→
            setWeiche(4, true);   // W4↑
            setWeiche(5, false);  // W5→
            setWeiche(6, false);  // W6→
            setWeiche(7, true);   // W7↑
            break;
    }
}

// Initialisierung
void setup() {
    Serial.begin(115200);
    while (!Serial) delay(10);
    Serial.println(F("Eisenbahnsteuerung Start"));
    
    // RP2040 Pins initialisieren
    // Eingänge (Taster)
    for (int i = 0; i <= 7; i++) {
        pinMode(i, INPUT_PULLUP);
    }
    
    // Ausgänge (Weichen + LEDs)
    for (int i = 8; i <= 25; i++) {
        pinMode(i, OUTPUT);
        digitalWrite(i, HIGH);  // Alles aus
    }
    
    // I2C starten
    Wire.begin();
    
    // Expander initialisieren
    writePCF8575(PCF8575_ADDR_0x20, pcf8575_0x20_state);
    writePCF8575(PCF8575_ADDR_0x21, pcf8575_0x21_state);
    writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
    
    // Starte im Grundzustand
    currentState = STATE_C;
    setHaltepunkteC();
    
    Serial.println(F("System bereit"));
}

// Hauptschleife
void loop() {
    static unsigned long lastDebounceTime = 0;
    const unsigned long debounceDelay = 50;
    
    // RP2040 Eingänge prüfen (Betriebsmodus-Taster)
    for (int i = 0; i <= 7; i++) {
        if (digitalRead(i) == LOW) {  // Taster gedrückt
            if ((millis() - lastDebounceTime) > debounceDelay) {
                lastDebounceTime = millis();
                
                switch(i) {
                    case 0: currentState = STATE_C; setHaltepunkteC(); break;
                    case 1: currentState = STATE_D; setHaltepunkteD(); break;
                    case 2: currentState = STATE_D1; setFahrstrasse(STATE_D1); break;
                    case 3: currentState = STATE_D2; setFahrstrasse(STATE_D2); break;
                    case 6: currentState = STATE_D3; setFahrstrasse(STATE_D3); break;
                    case 7: currentState = STATE_D4; setFahrstrasse(STATE_D4); break;
                }
                
                // Warte auf Loslassen
                while(digitalRead(i) == LOW) delay(10);
            }
        }
    }
    
    // Expander-Eingänge prüfen und verarbeiten
    uint16_t ext1_state = readPCF8575(PCF8575_ADDR_0x20);
    uint16_t ext2_state = readPCF8575(PCF8575_ADDR_0x21);
    processHaltepunkte(ext1_state, ext2_state);
    
    delay(10);  // Kleine Pause für Stabilität
}