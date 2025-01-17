# Datei: src\main.cpp

#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"  // Wichtig: Die existierende Pin-Konfiguration einbinden

// I2C-Adressen der PCF8575 Expander
#define PCF8575_ADDR_0x20 0x20  // Input Haltepunkte "grÃ¼n"
#define PCF8575_ADDR_0x21 0x21  // Input Haltepunkte "rot"
#define PCF8575_ADDR_0x22 0x22  // Output LEDs

// Speicherung der Expander-ZustÃ¤nde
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

// Haltepunkt-ZustÃ¤nde fÃ¼r C und D gemÃ¤ÃŸ Matrix 3.4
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

// Setzt die Haltepunkte fÃ¼r Zustand C
void setHaltepunkteC() {
    // Setze pcf8575_0x22_state fÃ¼r Haltepunkte (Pins 1-11)
    for (int i = 0; i < 11; i++) {
        if (haltepunkteC_gruen[i]) {
            // Aktiv LOW - Setze Bit auf 0 fÃ¼r LED an
            pcf8575_0x22_state &= ~(1 << (i + 1));
        } else {
            // Setze Bit auf 1 fÃ¼r LED aus
            pcf8575_0x22_state |= (1 << (i + 1));
        }
    }
    writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
}

// Setzt die Haltepunkte fÃ¼r Zustand D
void setHaltepunkteD() {
    // Setze pcf8575_0x22_state fÃ¼r Haltepunkte (Pins 1-11)
    for (int i = 0; i < 11; i++) {
        if (haltepunkteD_gruen[i]) {
            // Aktiv LOW - Setze Bit auf 0 fÃ¼r LED an
            pcf8575_0x22_state &= ~(1 << (i + 1));
        } else {
            // Setze Bit auf 1 fÃ¼r LED aus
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
        // PrÃ¼fe grÃ¼nen Taster (Extender 1)
        if (!(ext1_state & (1 << i))) {  // Taster gedrÃ¼ckt (aktiv LOW)
            // Setze entsprechende LED auf grÃ¼n
            pcf8575_0x22_state &= ~(1 << i);  // LED an (aktiv LOW)
            writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
        }
        
        // PrÃ¼fe roten Taster (Extender 2)
        if (!(ext2_state & (1 << i))) {  // Taster gedrÃ¼ckt (aktiv LOW)
            // Setze entsprechende LED auf aus (rot wird von Konsole gesteuert)
            pcf8575_0x22_state |= (1 << i);  // LED aus
            writePCF8575(PCF8575_ADDR_0x22, pcf8575_0x22_state);
        }
    }
}

// Setzt eine Weiche mit Impuls
void setWeiche(uint8_t weichenNr, bool abzweig) {
    uint8_t pin = 10 + (weichenNr - 1) * 2;  // Basis-Pin fÃ¼r Weiche
    if (!abzweig) pin++;  // FÃ¼r Geradeaus nÃ¤chsten Pin nehmen
    
    digitalWrite(pin, LOW);   // Impuls start
    delay(1000);             // 1 Sekunde Impuls
    digitalWrite(pin, HIGH);  // Impuls ende
}

// Setzt die Weichen fÃ¼r eine Fahrstrasse
void setFahrstrasse(SystemState fahrstrasse) {
    // Zuerst LED fÃ¼r Fahrstrasse setzen
    uint8_t ledBit = 12;  // Start-Bit fÃ¼r Fahrstrassen-LEDs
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
    
    // Weichen gemÃ¤ÃŸ Matrix stellen
    switch(fahrstrasse) {
        case STATE_D1:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, false);  // W2â†’
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, true);   // W6â†‘
            setWeiche(7, false);  // W7â†’
            break;
            
        case STATE_D2:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, true);   // W2â†‘
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, true);   // W6â†‘
            setWeiche(7, false);  // W7â†’
            break;
            
        case STATE_D3:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, false);  // W2â†’
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, false);  // W6â†’
            setWeiche(7, false);  // W7â†’
            break;
            
        case STATE_D4:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, false);  // W2â†’
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, false);  // W6â†’
            setWeiche(7, true);   // W7â†‘
            break;
    }
}

// Initialisierung
void setup() {
    Serial.begin(115200);
    while (!Serial) delay(10);
    Serial.println(F("Eisenbahnsteuerung Start"));
    
    // RP2040 Pins initialisieren
    // EingÃ¤nge (Taster)
    for (int i = 0; i <= 7; i++) {
        pinMode(i, INPUT_PULLUP);
    }
    
    // AusgÃ¤nge (Weichen + LEDs)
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
    
    // RP2040 EingÃ¤nge prÃ¼fen (Betriebsmodus-Taster)
    for (int i = 0; i <= 7; i++) {
        if (digitalRead(i) == LOW) {  // Taster gedrÃ¼ckt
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
    
    // Expander-EingÃ¤nge prÃ¼fen und verarbeiten
    uint16_t ext1_state = readPCF8575(PCF8575_ADDR_0x20);
    uint16_t ext2_state = readPCF8575(PCF8575_ADDR_0x21);
    processHaltepunkte(ext1_state, ext2_state);
    
    delay(10);  // Kleine Pause fÃ¼r StabilitÃ¤t
}



# Datei: include\PinConfig.h

#ifndef PINCONFIG_H
#define PINCONFIG_H

#include <Arduino.h>
#include <array>
#include <map>
#include <vector>
#include <string>

// Enum fÃ¼r Pin-Gruppen
enum class PinGroup : uint8_t {
    OPERATING_MODE,  // Betriebsmodus-Kontrollen (BASE, OP, D1-D4)
    MAIN_CONTROL,    // Hauptrelais (RL1, RL2)
    SWITCHES,        // Schaltrelais (W1-W7)
    STOP_POINTS,     // Haltepunkte (T1-T11)
    STATUS_LEDS,     // Status-LEDs
    COUNT
};

// Enum fÃ¼r GerÃ¤tetypen
enum class DeviceType : uint8_t {
    RP2040 = 0,
    EXTENDER = 1
};

// Struktur fÃ¼r GerÃ¤te-Konfiguration
struct Device {
    DeviceType type;
    uint8_t id;
    uint8_t address;  // I2C-Adresse (0 fÃ¼r RP2040)
    uint8_t maxPins;

    constexpr Device(DeviceType t, uint8_t i, uint8_t addr, uint8_t max)
        : type(t), id(i), address(addr), maxPins(max) {}
};

// Struktur fÃ¼r Pin-Konfiguration
struct Pin {
    uint8_t number;       // Pin-Nummer auf dem GerÃ¤t
    uint8_t deviceId;     // GerÃ¤te-ID
    PinGroup group;       // Pin-Gruppe
    bool isOutput;        // Ist der Pin ein Ausgang
    const char* name;     // Name des Pins
    const char* description; // Beschreibung des Pins

    constexpr Pin(uint8_t num, uint8_t dev, PinGroup grp, bool out,
                  const char* n, const char* desc = nullptr)
        : number(num), deviceId(dev), group(grp), isOutput(out),
          name(n), description(desc) {}
};

// Namespace fÃ¼r vordefinierte GerÃ¤te
namespace Devices {
    constexpr Device RP2040{DeviceType::RP2040, 0, 0x00, 30};  // RP2040 hat maximal 30 GPIO Pins
    constexpr Device EXT1{DeviceType::EXTENDER, 1, 0x20, 16};  // PCF8575 0x20
    constexpr Device EXT2{DeviceType::EXTENDER, 2, 0x21, 16};  // PCF8575 0x21
    constexpr Device EXT3{DeviceType::EXTENDER, 3, 0x22, 16};  // PCF8575 0x22
}

// Konstante fÃ¼r die maximale Anzahl von Haltepunkten
constexpr uint8_t MAX_HALTEPUNKTE = 11;

// Makro zur Definition von Pins mit Beschreibung
#define DEFINE_PIN(num, dev, group, out, name, desc) \
    Pin(num, dev.id, group, out, name, desc)

// PinConfig-Klasse zur Verwaltung der Pin-Konfiguration
class PinConfig {
public:
    // Konstanten
    static constexpr uint8_t I2C_SDA_PIN = 4;
    static constexpr uint8_t I2C_SCL_PIN = 5;
    static constexpr uint8_t MAX_EXTENDERS = 3;

    // Initialisierung und Validierung
    static bool validateConfiguration();
    static void generatePinMaps();
    static std::vector<std::string> validatePinMappings();

    // Gruppierung
    static std::vector<const Pin*> getPinsInGroup(PinGroup group);
    static bool isValidPin(const Pin& pin);

    // Dokumentationsgenerierung
    static void printPinConfiguration();

    // Pin nach Namen abrufen
    static const Pin* getPinByName(const char* name);

    // Definiere DEFAULT_PINS als statisches Mitglied mit C++17 Inline-Initialisierung
    static inline constexpr std::array<Pin, 61> DEFAULT_PINS = {
        // Betriebsmodus-Taster (RP2040 direkt)
        DEFINE_PIN(0, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_BASE",
                   "Taster Grundzustand"),
        DEFINE_PIN(1, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_OP",
                   "Taster Betriebszustand"),
        DEFINE_PIN(2, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D1",
                   "Taster Fahrstrasse D1"),
        DEFINE_PIN(3, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D2",
                   "Taster Fahrstrasse D2"),
        DEFINE_PIN(6, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D3",
                   "Taster Fahrstrasse D3"),
        DEFINE_PIN(7, Devices::RP2040, PinGroup::OPERATING_MODE, false, "T_D4",
                   "Taster Fahrstrasse D4"),

        // Hauptrelais (RP2040 direkt)
        DEFINE_PIN(8, Devices::RP2040, PinGroup::MAIN_CONTROL, true, "RL1",
                   "Relais Fahrspannungsumschaltung"),
        DEFINE_PIN(9, Devices::RP2040, PinGroup::MAIN_CONTROL, true, "RL2",
                   "Relais Richtungsumschaltung"),

        // Weichenrelais (RP2040 direkt)
        DEFINE_PIN(10, Devices::RP2040, PinGroup::SWITCHES, true, "R_W1â†‘",
                   "Relais Weiche 1 Abzweig"),
        DEFINE_PIN(11, Devices::RP2040, PinGroup::SWITCHES, true, "R_W1â†’",
                   "Relais Weiche 1 Geradeaus"),
        DEFINE_PIN(12, Devices::RP2040, PinGroup::SWITCHES, true, "R_W2â†‘",
                   "Relais Weiche 2 Abzweig"),
        DEFINE_PIN(13, Devices::RP2040, PinGroup::SWITCHES, true, "R_W2â†’",
                   "Relais Weiche 2 Geradeaus"),
        DEFINE_PIN(14, Devices::RP2040, PinGroup::SWITCHES, true, "R_W3â†‘",
                   "Relais Weiche 3 Abzweig"),
        DEFINE_PIN(15, Devices::RP2040, PinGroup::SWITCHES, true, "R_W3â†’",
                   "Relais Weiche 3 Geradeaus"),
        DEFINE_PIN(16, Devices::RP2040, PinGroup::SWITCHES, true, "R_W4â†‘",
                   "Relais Weiche 4 Abzweig"),
        DEFINE_PIN(17, Devices::RP2040, PinGroup::SWITCHES, true, "R_W4â†’",
                   "Relais Weiche 4 Geradeaus"),
        DEFINE_PIN(18, Devices::RP2040, PinGroup::SWITCHES, true, "R_W5â†‘",
                   "Relais Weiche 5 Abzweig"),
        DEFINE_PIN(19, Devices::RP2040, PinGroup::SWITCHES, true, "R_W5â†’",
                   "Relais Weiche 5 Geradeaus"),
        DEFINE_PIN(20, Devices::RP2040, PinGroup::SWITCHES, true, "R_W6â†‘",
                   "Relais Weiche 6 Abzweig"),
        DEFINE_PIN(21, Devices::RP2040, PinGroup::SWITCHES, true, "R_W6â†’",
                   "Relais Weiche 6 Geradeaus"),
        DEFINE_PIN(22, Devices::RP2040, PinGroup::SWITCHES, true, "R_W7â†‘",
                   "Relais Weiche 7 Abzweig"),
        DEFINE_PIN(23, Devices::RP2040, PinGroup::SWITCHES, true, "R_W7â†’",
                   "Relais Weiche 7 Geradeaus"),

        // Status LEDs auf RP2040
        DEFINE_PIN(24, Devices::RP2040, PinGroup::STATUS_LEDS, true, "L_C",
                   "LED Grundzustand"),
        DEFINE_PIN(25, Devices::RP2040, PinGroup::STATUS_LEDS, true, "L_D",
                   "LED Betriebszustand"),

        // Extender 1 (0x20) - Haltepunkt-Taster A
        DEFINE_PIN(1, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_1A",
                   "Taster Haltepunkt 1A"),
        DEFINE_PIN(2, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_2A",
                   "Taster Haltepunkt 2A"),
        DEFINE_PIN(3, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_3A",
                   "Taster Haltepunkt 3A"),
        DEFINE_PIN(4, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_4A",
                   "Taster Haltepunkt 4A"),
        DEFINE_PIN(5, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_5A",
                   "Taster Haltepunkt 5A"),
        DEFINE_PIN(6, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_6A",
                   "Taster Haltepunkt 6A"),
        DEFINE_PIN(7, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_7A",
                   "Taster Haltepunkt 7A"),
        DEFINE_PIN(8, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_8A",
                   "Taster Haltepunkt 8A"),
        DEFINE_PIN(9, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_9A",
                   "Taster Haltepunkt 9A"),
        DEFINE_PIN(10, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_10A",
                   "Taster Haltepunkt 10A"),
        DEFINE_PIN(11, Devices::EXT1, PinGroup::STOP_POINTS, false, "T_11A",
                   "Taster Haltepunkt 11A"),

        // Extender 2 (0x21) - Haltepunkt-Taster B
        DEFINE_PIN(1, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_1B",
                   "Taster Haltepunkt 1B"),
        DEFINE_PIN(2, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_2B",
                   "Taster Haltepunkt 2B"),
        DEFINE_PIN(3, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_3B",
                   "Taster Haltepunkt 3B"),
        DEFINE_PIN(4, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_4B",
                   "Taster Haltepunkt 4B"),
        DEFINE_PIN(5, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_5B",
                   "Taster Haltepunkt 5B"),
        DEFINE_PIN(6, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_6B",
                   "Taster Haltepunkt 6B"),
        DEFINE_PIN(7, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_7B",
                   "Taster Haltepunkt 7B"),
        DEFINE_PIN(8, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_8B",
                   "Taster Haltepunkt 8B"),
        DEFINE_PIN(9, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_9B",
                   "Taster Haltepunkt 9B"),
        DEFINE_PIN(10, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_10B",
                   "Taster Haltepunkt 10B"),
        DEFINE_PIN(11, Devices::EXT2, PinGroup::STOP_POINTS, false, "T_11B",
                   "Taster Haltepunkt 11B"),

        // Extender 3 (0x22) - LEDs
        DEFINE_PIN(1, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_1A",
                   "LED Haltepunkt 1A"),
        DEFINE_PIN(2, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_2A",
                   "LED Haltepunkt 2A"),
        DEFINE_PIN(3, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_3A",
                   "LED Haltepunkt 3A"),
        DEFINE_PIN(4, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_4A",
                   "LED Haltepunkt 4A"),
        DEFINE_PIN(5, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_5A",
                   "LED Haltepunkt 5A"),
        DEFINE_PIN(6, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_6A",
                   "LED Haltepunkt 6A"),
        DEFINE_PIN(7, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_7A",
                   "LED Haltepunkt 7A"),
        DEFINE_PIN(8, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_8A",
                   "LED Haltepunkt 8A"),
        DEFINE_PIN(9, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_9A",
                   "LED Haltepunkt 9A"),
        DEFINE_PIN(10, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_10A",
                   "LED Haltepunkt 10A"),
        DEFINE_PIN(11, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_11A",
                   "LED Haltepunkt 11A"),
        DEFINE_PIN(12, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D1",
                   "LED FahrstraÃŸe D1"),
        DEFINE_PIN(13, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D2",
                   "LED FahrstraÃŸe D2"),
        DEFINE_PIN(14, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D3",
                   "LED FahrstraÃŸe D3"),
        DEFINE_PIN(15, Devices::EXT3, PinGroup::STATUS_LEDS, true, "L_D4",
                   "LED FahrstraÃŸe D4")
    };

private:
    static std::map<PinGroup, std::vector<const Pin*>> groupPinMap;
    static std::map<std::string, const Pin*> pinNameMap;

    friend class PinManager;
};

#endif // PINCONFIG_H



# Datei: platformio.ini

[env:pico]
platform = https://github.com/maxgerhardt/platform-raspberrypi.git
board = rpipico
framework = arduino
monitor_speed = 115200

lib_deps =
    xreef/PCF8575 library @ ^2.0.0

; C++17 and exceptions
build_flags =
    -std=gnu++17
    -I include
    -I src
    -fexceptions
    -DDEBUG  ; Aktiviere Debug-Ausgaben (entfernen fÃ¼r Release)

; Debug settings
build_type = debug
debug_tool = picoprobe



