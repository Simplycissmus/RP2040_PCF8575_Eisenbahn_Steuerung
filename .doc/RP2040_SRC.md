# Datei: src\Haltepunktsteuerung.cpp

// src/Haltepunktsteuerung.cpp
#include "Haltepunktsteuerung.h"
#include "StateManager.h" // FÃ¼r die Definition von SystemState
#include <Wire.h>
#include <string.h>

// Externe Instanz von StateManager
extern StateManager stateManager;

// Konstruktor
Haltepunktsteuerung::Haltepunktsteuerung() {}

// Setze Haltepunkte fÃ¼r Zustand C
void Haltepunktsteuerung::setHaltepunkteC() {
    // ZustÃ¤nde gemÃ¤ÃŸ der Dokumentation fÃ¼r Zustand C
    bool haltepunkteC_gruen[] = {
        true,    // 1A
        false,   // 2A
        false,   // 3A
        false,   // 4A
        false,   // 5A
        true,    // 6A
        true,    // 7A
        false,   // 8A
        false,   // 9A
        false,   // 10A
        true     // 11A
    };

    for (int i = 0; i < 11; i++) {
        uint8_t ledPin = i + 1; // L_1A bis L_11A sind Pins 1 bis 11 am Extender 3 (0x22)
        setHaltepunktLED(ledPin, haltepunkteC_gruen[i]);
    }
}

// Setze Haltepunkte fÃ¼r Zustand D
void Haltepunktsteuerung::setHaltepunkteD() {
    // ZustÃ¤nde gemÃ¤ÃŸ der Dokumentation fÃ¼r Zustand D
    bool haltepunkteD_gruen[] = {
        false,   // 1A
        true,    // 2A
        false,   // 3A
        false,   // 4A
        false,   // 5A
        true,    // 6A
        false,   // 7A
        false,   // 8A
        false,   // 9A
        false,   // 10A
        true     // 11A
    };

    for (int i = 0; i < 11; i++) {
        uint8_t ledPin = i + 1; // L_1A bis L_11A sind Pins 1 bis 11 am Extender 3 (0x22)
        setHaltepunktLED(ledPin, haltepunkteD_gruen[i]);
    }
}

// Prozessiere Haltepunkte basierend auf Tastereingaben
void Haltepunktsteuerung::processHaltepunkte() {
    // Lesen Sie die Taster von Extender 1 (grÃ¼n) und Extender 2 (rot)
    Wire.requestFrom(0x20, (uint8_t)2);
    uint16_t ext1_state = 0xFFFF;
    if (Wire.available() >= 2) {
        ext1_state = Wire.read() | (Wire.read() << 8);
    }

    Wire.requestFrom(0x21, (uint8_t)2);
    uint16_t ext2_state = 0xFFFF;
    if (Wire.available() >= 2) {
        ext2_state = Wire.read() | (Wire.read() << 8);
    }

    // Nur im Betriebszustand aktiv
    if (stateManager.getCurrentState() != SystemState::STATE_D) {
        return;
    }

    for (int i = 0; i < 11; i++) {
        // ÃœberprÃ¼fen der grÃ¼nen Taster (Extender 1)
        if (!(ext1_state & (1 << i))) {  // Taster gedrÃ¼ckt (Bit i)
            uint8_t ledPin = i + 1; // L_1A bis L_11A sind Pins 1 bis 11 am Extender 3 (0x22)
            setHaltepunktLED(ledPin, true);
        }

        // ÃœberprÃ¼fen der roten Taster (Extender 2)
        if (!(ext2_state & (1 << i))) {  // Taster gedrÃ¼ckt (Bit i)
            // Rote LEDs werden von der Konsole gesteuert
            // Hier kÃ¶nnen Sie zusÃ¤tzliche Logik hinzufÃ¼gen, falls erforderlich
            uint8_t ledPin = i + 1; // L_1A bis L_11A sind Pins 1 bis 11 am Extender 3 (0x22)
            setHaltepunktLED(ledPin, false);
        }
    }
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

    // Schreiben des neuen Zustands zurÃ¼ck zum Extender 3 (0x22)
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(ext3_state));
    Wire.write(highByte(ext3_state));
    Wire.endTransmission();
}



# Datei: src\main.cpp

// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "Utilities.h"

// Instanziierung der Manager
StateManager stateManager;
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;

// Timer fÃ¼r Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

// Liste aller LED-Namen zur Startsequenz
const char* ledNames[] = {
    "L_C", "L_D",  
    "L_1A", "L_2A", "L_3A", "L_4A", "L_5A",
    "L_6A", "L_7A", "L_8A", "L_9A", "L_10A",
    "L_11A", "L_D1", "L_D2", "L_D3", "L_D4"
};
const int totalLEDs = sizeof(ledNames) / sizeof(ledNames[0]);

// Funktion zur DurchfÃ¼hrung der Startsequenz
void startSequence() {
    Serial.println(F("Starte lustige Startsequenz..."));
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);  // LED einschalten
        delay(100);                            // 100 ms warten
        PinConfig::setLED(ledNames[i], false); // LED ausschalten
        delay(50);                             // 50 ms warten
    }

    // Alle LEDs blinken zweimal zur BestÃ¤tigung
    for (int blink = 0; blink < 2; blink++) {
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], true);  // LED einschalten
        }
        delay(200);
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], false); // LED ausschalten
        }
        delay(200);
    }
    Serial.println(F("Startsequenz abgeschlossen."));
}

// Funktion zur Verarbeitung der Eingaben und Bestimmung des neuen Zustands
SystemState handleInputs() {
    // Lesen Sie die TastereingÃ¤nge und bestimmen Sie den neuen Zustand

    // Beispiel: Wenn T_C gedrÃ¼ckt, setze auf STATE_C
    if (PinConfig::isButtonPressed("T_C")) {
        return SystemState::STATE_C;
    }

    // Wenn T_D gedrÃ¼ckt, setze auf STATE_D
    if (PinConfig::isButtonPressed("T_D")) {
        return SystemState::STATE_D;
    }

    // Fahrstrassen-Taster
    if (PinConfig::isButtonPressed("T_D1")) {
        return SystemState::STATE_D1;
    }
    if (PinConfig::isButtonPressed("T_D2")) {
        return SystemState::STATE_D2;
    }
    if (PinConfig::isButtonPressed("T_D3")) {
        return SystemState::STATE_D3;
    }
    if (PinConfig::isButtonPressed("T_D4")) {
        return SystemState::STATE_D4;
    }

    // Kein Zustandswechsel
    return stateManager.getCurrentState();
}

void setup() {
    Serial.begin(115200);
    // Entfernt: while (!Serial) delay(10);
    Serial.println(F("Eisenbahnsteuerung Start"));

    // Initialisiere die Pin-Konfiguration
    PinConfig::initializePins();

    // I2C starten
    Wire.begin();

    // Expander initialisieren
    PinConfig::initializeExpanders();

    // FÃ¼hre die lustige Startsequenz aus
    startSequence();

    // Starte im Grundzustand
    stateManager.setState(SystemState::STATE_C);
    haltepunktsteuerung.setHaltepunkteC();

    Serial.println(F("System bereit"));
}

void loop() {
    // Eingaben verarbeiten
    SystemState newState = handleInputs();
    if (newState != stateManager.getCurrentState()) {
        stateManager.setState(newState);
        // Zustandswechsel
        switch(newState) {
            case SystemState::STATE_C:
                haltepunktsteuerung.setHaltepunkteC();
                break;
            case SystemState::STATE_D:
                haltepunktsteuerung.setHaltepunkteD();
                break;
            case SystemState::STATE_D1:
                weichensteuerung.setFahrstrasseD1();
                break;
            case SystemState::STATE_D2:
                weichensteuerung.setFahrstrasseD2();
                break;
            case SystemState::STATE_D3:
                weichensteuerung.setFahrstrasseD3();
                break;
            case SystemState::STATE_D4:
                weichensteuerung.setFahrstrasseD4();
                break;
            default:
                break;
        }
    }

    // Haltepunkte verarbeiten
    haltepunktsteuerung.processHaltepunkte();

    // Weichen aktualisieren
    weichensteuerung.update();

    // Debug-Ausgabe
    unsigned long currentMillis = millis();
    if (currentMillis - lastDebugTime >= debugInterval) {
        lastDebugTime = currentMillis;

        // I2C Status Ã¼berprÃ¼fen
        const uint8_t i2cAddresses[] = {0x20, 0x21, 0x22};
        const char* addressNames[] = {"Extender1 (0x20)", "Extender2 (0x21)", "Extender3 (0x22)"};
        Serial.println(F("----- Debug Information -----"));

        for (int i = 0; i < 3; i++) {
            Wire.beginTransmission(i2cAddresses[i]);
            uint8_t error = Wire.endTransmission();
            if (error == 0) {
                Serial.print(addressNames[i]);
                Serial.println(F(": OK"));
            } else {
                Serial.print(addressNames[i]);
                Serial.print(F(": Error "));
                Serial.println(error);
            }
        }

        // Aktuellen Zustand ausgeben
        Serial.print(F("Current State: "));
        Serial.println(stateManager.getStateName());

        Serial.println(F("------------------------------"));
    }

    delay(10); // Kleine Pause fÃ¼r StabilitÃ¤t
}



# Datei: src\PinConfig.cpp

// src/PinConfig.cpp
#include "PinConfig.h"
#include <string.h>
#include <Arduino.h>
#include <Wire.h>

// Definition der Pins
Pin PinConfig::pins[PinConfig::TOTAL_PINS] = {
    // Betriebsmodus-Taster (RP2040 direkt)
    Pin(0, DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_C", "Taster Grundzustand"),
    Pin(1, DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D", "Taster Betriebszustand"),
    Pin(2, DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D1", "Taster Fahrstrasse D1"),
    Pin(3, DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D2", "Taster Fahrstrasse D2"),
    Pin(4, DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D3", "Taster Fahrstrasse D3"),
    Pin(5, DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D4", "Taster Fahrstrasse D4"),

    // Hauptrelais (RP2040 direkt)
    Pin(6, DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL1", "Relais Fahrspannungsumschaltung"),
    Pin(7, DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL2", "Relais Richtungsumschaltung"),

    // Weichenrelais (RP2040 direkt)
    Pin(8, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1â†‘", "Relais Weiche 1 Abzweig"),
    Pin(9, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1â†’", "Relais Weiche 1 Geradeaus"),
    Pin(10, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2â†‘", "Relais Weiche 2 Abzweig"),
    Pin(11, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2â†’", "Relais Weiche 2 Geradeaus"),
    Pin(12, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3â†‘", "Relais Weiche 3 Abzweig"),
    Pin(13, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3â†’", "Relais Weiche 3 Geradeaus"),
    Pin(14, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4â†‘", "Relais Weiche 4 Abzweig"),
    Pin(15, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4â†’", "Relais Weiche 4 Geradeaus"),
    Pin(16, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5â†‘", "Relais Weiche 5 Abzweig"),
    Pin(17, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5â†’", "Relais Weiche 5 Geradeaus"),
    Pin(18, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6â†‘", "Relais Weiche 6 Abzweig"),
    Pin(19, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6â†’", "Relais Weiche 6 Geradeaus"),
    Pin(20, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7â†‘", "Relais Weiche 7 Abzweig"),
    Pin(21, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7â†’", "Relais Weiche 7 Geradeaus"),

    // Status LEDs auf RP2040
Pin(22, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_C", "LED Grundzustand"),
    Pin(23, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_D", "LED Betriebszustand"),

    // Extender 1 (0x20) - Haltepunkt-Taster A
    Pin(1, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_1A", "Taster Haltepunkt 1A"),
    Pin(2, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_2A", "Taster Haltepunkt 2A"),
    Pin(3, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_3A", "Taster Haltepunkt 3A"),
    Pin(4, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_4A", "Taster Haltepunkt 4A"),
    Pin(5, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_5A", "Taster Haltepunkt 5A"),
    Pin(6, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_6A", "Taster Haltepunkt 6A"),
    Pin(7, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_7A", "Taster Haltepunkt 7A"),
    Pin(8, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_8A", "Taster Haltepunkt 8A"),
    Pin(9, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_9A", "Taster Haltepunkt 9A"),
    Pin(10, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_10A", "Taster Haltepunkt 10A"),
    Pin(11, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_11A", "Taster Haltepunkt 11A"),

    // Extender 2 (0x21) - Haltepunkt-Taster B
    Pin(1, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_1B", "Taster Haltepunkt 1B"),
    Pin(2, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_2B", "Taster Haltepunkt 2B"),
    Pin(3, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_3B", "Taster Haltepunkt 3B"),
    Pin(4, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_4B", "Taster Haltepunkt 4B"),
    Pin(5, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_5B", "Taster Haltepunkt 5B"),
    Pin(6, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_6B", "Taster Haltepunkt 6B"),
    Pin(7, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_7B", "Taster Haltepunkt 7B"),
    Pin(8, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_8B", "Taster Haltepunkt 8B"),
    Pin(9, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_9B", "Taster Haltepunkt 9B"),
    Pin(10, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_10B", "Taster Haltepunkt 10B"),
    Pin(11, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_11B", "Taster Haltepunkt 11B"),

    // Extender 3 (0x22) - LEDs
    Pin(1, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_1A", "LED Haltepunkt 1A"),
    Pin(2, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_2A", "LED Haltepunkt 2A"),
    Pin(3, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_3A", "LED Haltepunkt 3A"),
    Pin(4, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_4A", "LED Haltepunkt 4A"),
    Pin(5, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_5A", "LED Haltepunkt 5A"),
    Pin(6, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_6A", "LED Haltepunkt 6A"),
    Pin(7, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_7A", "LED Haltepunkt 7A"),
    Pin(8, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_8A", "LED Haltepunkt 8A"),
    Pin(9, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_9A", "LED Haltepunkt 9A"),
    Pin(10, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_10A", "LED Haltepunkt 10A"),
    Pin(11, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_11A", "LED Haltepunkt 11A"),
    Pin(12, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D1", "LED FahrstraÃŸe D1"),
    Pin(13, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D2", "LED FahrstraÃŸe D2"),
    Pin(14, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D3", "LED FahrstraÃŸe D3"),
    Pin(15, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D4", "LED FahrstraÃŸe D4")
};

// Initialisierung der Pins
void PinConfig::initializePins() {
    setupPinModes();
}

// Initialisierung der Expanders
void PinConfig::initializeExpanders() {
    setupExpanders();
}

// Setup der Pin-Modi
void PinConfig::setupPinModes() {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        Pin currentPin = pins[i];
        if (currentPin.deviceType == DeviceType::RP2040) {
            if (currentPin.isOutput) {
                pinMode(currentPin.number, OUTPUT);
                digitalWrite(currentPin.number, HIGH); // StandardmÃ¤ÃŸig aus (Active-LOW)
            } else {
                pinMode(currentPin.number, INPUT_PULLUP);
            }
        }
    }
}

// Setup der I/O-Expanders
void PinConfig::setupExpanders() {
    // Initialisiere alle Expanders mit 0xFFFF (alle HIGH - LEDs aus)
    uint16_t defaultHigh = 0xFFFF;

    // Extender 1 (0x20) - Haltepunkt-Taster A
    Wire.beginTransmission(0x20);
    Wire.write(lowByte(defaultHigh));
    Wire.write(highByte(defaultHigh));
    Wire.endTransmission();

    // Extender 2 (0x21) - Haltepunkt-Taster B
    Wire.beginTransmission(0x21);
    Wire.write(lowByte(defaultHigh));
    Wire.write(highByte(defaultHigh));
    Wire.endTransmission();

    // Extender 3 (0x22) - LEDs
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(defaultHigh));
    Wire.write(highByte(defaultHigh));
    Wire.endTransmission();
}

// Funktion zur ÃœberprÃ¼fung, ob ein Button gedrÃ¼ckt ist
bool PinConfig::isButtonPressed(const char* name) {
    const Pin* pin = getPinByName(name);
    if (pin == nullptr) return false;

    if (pin->deviceType == DeviceType::RP2040) {
        return digitalRead(pin->number) == LOW;
    } else if (pin->deviceType == DeviceType::EXTENDER) {
        // Lesen von I/O-Expandern
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2);
        if (Wire.available() < 2) return false;
        uint16_t state = Wire.read() | (Wire.read() << 8);
        return (state & (1 << (pin->number - 1))) == 0; // Bit-Indexierung bei 0
    }

    return false;
}

// Funktion zum Setzen einer LED
void PinConfig::setLED(const char* name, bool state) {
    const Pin* pin = getPinByName(name);
    if (pin == nullptr) {
        Serial.print("LED ");
        Serial.print(name);
        Serial.println(" nicht gefunden!");
        return;
    }

    if (!pin->isOutput) {
        Serial.print("Pin ");
        Serial.print(name);
        Serial.println(" ist keine LED!");
        return;
    }

    if (pin->deviceType == DeviceType::RP2040) {
        digitalWrite(pin->number, state ? LOW : HIGH); // Aktiv LOW fÃ¼r LEDs
    } else {
        // LEDs Ã¼ber I/O-Expander steuern
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2);
        uint16_t stateExt = 0xFFFF;
        if (Wire.available() >= 2) {
            stateExt = Wire.read() | (Wire.read() << 8);
        }

        if (state) {
            stateExt &= ~(1 << (pin->number - 1)); // LED an (LOW)
        } else {
            stateExt |= (1 << (pin->number - 1));  // LED aus (HIGH)
        }

        Wire.beginTransmission(pin->extenderAddress);
        Wire.write(lowByte(stateExt));
        Wire.write(highByte(stateExt));
        Wire.endTransmission();
    }
}

// Hilfsfunktion zum Abrufen eines Pins nach Namen
const Pin* PinConfig::getPinByName(const char* name) {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        if (strcmp(pins[i].name, name) == 0) {
            return &pins[i];
        }
    }
    return nullptr;
}



# Datei: src\StateManager.cpp

// src/StateManager.cpp
#include "StateManager.h"

StateManager::StateManager() : currentState(SystemState::STATE_C) {}

SystemState StateManager::getCurrentState() const {
    return currentState;
}

void StateManager::setState(SystemState newState) {
    currentState = newState;
    // ZusÃ¤tzliche Logik bei ZustandsÃ¤nderung kann hier hinzugefÃ¼gt werden
}

const char* StateManager::getStateName() const {
    switch(currentState) {
        case SystemState::STATE_C:
            return "STATE_C";
        case SystemState::STATE_D:
            return "STATE_D";
        case SystemState::STATE_D1:
            return "STATE_D1";
        case SystemState::STATE_D2:
            return "STATE_D2";
        case SystemState::STATE_D3:
            return "STATE_D3";
        case SystemState::STATE_D4:
            return "STATE_D4";
        default:
            return "UNKNOWN";
    }
}



# Datei: src\Utilities.cpp

// src/Utilities.cpp
#include "Utilities.h"

// Implementierung der Debounce-Funktion
bool Utilities::debounceButton(bool currentState, bool& lastState, unsigned long& lastDebounceTime, unsigned long debounceDelay) {
    if (currentState != lastState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (currentState != lastState) {
            lastState = currentState;
            return true;
        }
    }

    return false;
}

// Implementierung der Fehlerbehandlung
void Utilities::handleError(const char* errorMessage) {
    Serial.println(errorMessage);
    // Weitere Fehlerbehandlung kann hier hinzugefÃ¼gt werden
    while (1) {
        delay(1000); // Endlosschleife bei schwerwiegenden Fehlern
    }
}



# Datei: src\Weichensteuerung.cpp

// src/Weichensteuerung.cpp
#include "Weichensteuerung.h"
#include "StateManager.h" // FÃ¼r die Definition von SystemState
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

// Update-Funktion, die regelmÃ¤ÃŸig im Hauptloop aufgerufen wird
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // PrÃ¼fen, ob der Schaltimpuls beendet werden soll
            if (currentMillis - weichenStatus[i].startTime >= 1000) { // 1 Sekunde Impuls
                uint8_t pin = weichenStatus[i].abzweig ? (8 + i * 2) : (9 + i * 2);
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
    if (weichenNr < 1 || weichenNr > 7) return; // UngÃ¼ltige Weichen-Nummer

    int index = weichenNr - 1;
    if (weichenStatus[index].aktiv) {
        Serial.print("Weiche ");
        Serial.print(weichenNr);
        Serial.println(" ist bereits aktiv.");
        return; // Weiche ist bereits aktiv
    }

    uint8_t pin = abzweig ? (8 + index * 2) : (9 + index * 2);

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
    // LED-Steuerung Ã¼ber Extender 3 (0x22)
    // Aktiv LOW - LED an
    // Zuerst alle Fahrstrassen-LEDs ausschalten
    Wire.beginTransmission(0x22);
    Wire.write(0xFF); // Alle Bits auf HIGH (LEDs aus)
    Wire.write(0xFF);
    Wire.endTransmission();

    // Aktivieren der gewÃ¤hlten Fahrstrasse-LED
    uint8_t ledPin;
    switch(fahrstrasse) {
        case SystemState::STATE_D1:
            ledPin = 12;
            break;
        case SystemState::STATE_D2:
            ledPin = 13;
            break;
        case SystemState::STATE_D3:
            ledPin = 14;
            break;
        case SystemState::STATE_D4:
            ledPin = 15;
            break;
        default:
            return;
    }

    // Setze entsprechende LED auf LOW (an)
    Wire.requestFrom(0x22, (uint8_t)2);
    uint16_t currentState = 0xFFFF;
    if (Wire.available() >= 2) {
        currentState = Wire.read() | (Wire.read() << 8);
    }
    currentState &= ~(1 << (ledPin - 12)); // Setze nur das entsprechende Bit auf LOW
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(currentState));
    Wire.write(highByte(currentState));
    Wire.endTransmission();

    // Weichen gemÃ¤ÃŸ Fahrstrasse setzen
    switch(fahrstrasse) {
        case SystemState::STATE_D1:
            setWeiche(1, true);  // W1â†‘
            setWeiche(2, false); // W2â†’
            setWeiche(3, false); // W3â†’
            setWeiche(4, true);  // W4â†‘
            setWeiche(5, false); // W5â†’
            setWeiche(6, true);  // W6â†‘
            setWeiche(7, false); // W7â†’
            break;

        case SystemState::STATE_D2:
            setWeiche(1, true);  // W1â†‘
            setWeiche(2, true);  // W2â†‘
            setWeiche(3, false); // W3â†’
            setWeiche(4, true);  // W4â†‘
            setWeiche(5, false); // W5â†’
            setWeiche(6, true);  // W6â†‘
            setWeiche(7, false); // W7â†’
            break;

        case SystemState::STATE_D3:
            setWeiche(1, true);  // W1â†‘
            setWeiche(2, false); // W2â†’
            setWeiche(3, false); // W3â†’
            setWeiche(4, true);  // W4â†‘
            setWeiche(5, false); // W5â†’
            setWeiche(6, false); // W6â†’
            setWeiche(7, false); // W7â†’
            break;

        case SystemState::STATE_D4:
            setWeiche(1, true);  // W1â†‘
            setWeiche(2, false); // W2â†’
            setWeiche(3, false); // W3â†’
            setWeiche(4, true);  // W4â†‘
            setWeiche(5, false); // W5â†’
            setWeiche(6, false); // W6â†’
            setWeiche(7, true);  // W7â†‘
            break;
    }
}



# Datei: include\Haltepunktsteuerung.h

// include/Haltepunktsteuerung.h
#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// VorwÃ¤rtsdeklaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    void setHaltepunkteC();
    void setHaltepunkteD();
    void processHaltepunkte();

private:
    void setHaltepunktLED(uint8_t pin, bool aktiv);
};

#endif // HALTEPUNKTSTEUERUNG_H



# Datei: include\PinConfig.h

// include/PinConfig.h
#ifndef PINCONFIG_H
#define PINCONFIG_H

#include <Arduino.h>
#include <Wire.h>

// Enum fÃ¼r Pin-Gruppen
enum class PinGroup : uint8_t {
    OPERATING_MODE,  // Betriebsmodus-Kontrollen (T_C, T_D, T_D1-D4)
    MAIN_CONTROL,    // Hauptrelais (RL1, RL2)
    SWITCHES,        // Schaltrelais (W1-W7)
    STOP_POINTS,     // Haltepunkte (T_1A-T_11A, T_1B-T_11B)
    STATUS_LEDS      // Status-LEDs
};

// Enum fÃ¼r GerÃ¤tetypen
enum class DeviceType : uint8_t {
    RP2040 = 0,
    EXTENDER = 1
};

// Struktur fÃ¼r Pin-Konfiguration
struct Pin {
    uint8_t number;              // Pin-Nummer auf dem GerÃ¤t (RP2040 GPIO oder Extender-Pin)
    DeviceType deviceType;       // GerÃ¤tetyp
    uint8_t extenderAddress;     // I2C-Adresse des Extenders (0 fÃ¼r RP2040)
    PinGroup group;              // Pin-Gruppe
    bool isOutput;               // Ist der Pin ein Ausgang
    const char* name;            // Name des Pins
    const char* description;     // Beschreibung des Pins

    Pin(uint8_t num, DeviceType type, uint8_t addr, PinGroup grp, bool out, const char* n, const char* desc = nullptr)
        : number(num), deviceType(type), extenderAddress(addr), group(grp), isOutput(out), name(n), description(desc) {}
};

// Klasse zur Verwaltung der Pin-Konfiguration
class PinConfig {
public:
    // Initialisierung der Pins und Expanders
    static void initializePins();
    static void initializeExpanders();

    // Funktion zur ÃœberprÃ¼fung, ob ein Button gedrÃ¼ckt ist
    static bool isButtonPressed(const char* name);

    // Funktion zum Setzen einer LED
    static void setLED(const char* name, bool state);

      // Setup der Pin-Modi
    static void setupPinModes();

    // Setup der I/O-Expanders
    static void setupExpanders();

private:
    // Anzahl der Pins
    static const uint8_t TOTAL_PINS = 61;

    // Array der Pins
    static Pin pins[TOTAL_PINS];

    // Hilfsfunktionen
    static const Pin* getPinByName(const char* name);
};

#endif // PINCONFIG_H



# Datei: include\StateManager.h

// include/StateManager.h
#ifndef STATEMANAGER_H
#define STATEMANAGER_H

// Enum fÃ¼r SystemzustÃ¤nde
enum class SystemState {
    STATE_C,    // Grundzustand
    STATE_D,    // Betriebszustand
    STATE_D1,   // Fahrstrasse 1
    STATE_D2,   // Fahrstrasse 2
    STATE_D3,   // Fahrstrasse 3
    STATE_D4    // Fahrstrasse 4
};

// Klasse zur Verwaltung der SystemzustÃ¤nde
class StateManager {
public:
    StateManager();
    SystemState getCurrentState() const;
    void setState(SystemState newState);
    const char* getStateName() const;

private:
    SystemState currentState;
};

#endif // STATEMANAGER_H



# Datei: include\Utilities.h

// include/Utilities.h
#ifndef UTILITIES_H
#define UTILITIES_H

#include <Arduino.h>

// Klasse fÃ¼r Hilfsfunktionen
class Utilities {
public:
    // Debounce-Funktion fÃ¼r Taster
    static bool debounceButton(bool currentState, bool& lastState, unsigned long& lastDebounceTime, unsigned long debounceDelay);

    // Fehlerbehandlung
    static void handleError(const char* errorMessage);
};

#endif // UTILITIES_H



# Datei: include\Weichensteuerung.h

// include/Weichensteuerung.h
#ifndef WEICHENSTEUERUNG_H
#define WEICHENSTEUERUNG_H

#include "PinConfig.h"
#include <Arduino.h>

// VorwÃ¤rtsdeklaration
enum class SystemState;

// Struktur zur Verfolgung des Weichenzustands
struct WeicheStatus {
    bool schalten;           // Ob die Weiche geschaltet werden soll
    bool abzweig;            // Richtung der Weiche
    unsigned long startTime; // Startzeit des Schaltimpulses
    bool aktiv;              // Ob die Weiche gerade geschaltet wird
};

class Weichensteuerung {
public:
    Weichensteuerung();
    void update(); // Muss regelmÃ¤ÃŸig im Hauptloop aufgerufen werden

    void setFahrstrasseD1();
    void setFahrstrasseD2();
    void setFahrstrasseD3();
    void setFahrstrasseD4();

private:
    void setWeiche(uint8_t weichenNr, bool abzweig);
    void setFahrstrasse(SystemState fahrstrasse);

    // Array zur Verfolgung des Status der Weichen (1 bis 7)
    WeicheStatus weichenStatus[7];
};

#endif // WEICHENSTEUERUNG_H



# Datei: platformio.ini

[env:pico]
platform = https://github.com/maxgerhardt/platform-raspberrypi.git
board = rpipico
framework = arduino
monitor_speed = 115200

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



