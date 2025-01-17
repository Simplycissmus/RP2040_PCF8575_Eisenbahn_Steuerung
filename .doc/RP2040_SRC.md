# Datei: src\ButtonHandler.cpp

#include "ButtonHandler.h"
#include "Haltepunktsteuerung.h"  // VollstÃ¤ndige Klassendefinition hinzugefÃ¼gt
#include "StateManager.h"
#include "PinConfig.h"

ButtonHandler::ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung)
    : stateManager(stateManager), haltepunktsteuerung(haltepunktsteuerung) {}

SystemState ButtonHandler::handleButtons() {
    if (PinConfig::isButtonPressed("T_C")) {
        stateManager.setState(SystemState::STATE_C);
        return SystemState::STATE_C;
    }
    if (PinConfig::isButtonPressed("T_D")) {
        stateManager.setState(SystemState::STATE_D);
        return SystemState::STATE_D;
    }
    if (PinConfig::isButtonPressed("T_D1")) {
        stateManager.setState(SystemState::STATE_D1);
        return SystemState::STATE_D1;
    }
    if (PinConfig::isButtonPressed("T_D2")) {
        stateManager.setState(SystemState::STATE_D2);
        return SystemState::STATE_D2;
    }
    if (PinConfig::isButtonPressed("T_D3")) {
        stateManager.setState(SystemState::STATE_D3);
        return SystemState::STATE_D3;
    }
    if (PinConfig::isButtonPressed("T_D4")) {
        stateManager.setState(SystemState::STATE_D4);
        return SystemState::STATE_D4;
    }
    return stateManager.getCurrentState();
}

void ButtonHandler::handleHaltepunktButtons() {
    // Extender 1 (0x20) -> T_1A..T_11A
    uint16_t ext1_state = haltepunktsteuerung.readExtender(0x20);
    // Extender 2 (0x21) -> T_1B..T_11B
    uint16_t ext2_state = haltepunktsteuerung.readExtender(0x21);

    // GrÃ¼ne Taster A => LED an
    for (int i = 0; i < 11; i++) {
        if (!(ext1_state & (1 << i))) {
            // T_iA gedrÃ¼ckt => grÃ¼n an
            haltepunktsteuerung.setHaltepunktLED(i + 1, true);
        }
    }

    // Rote Taster B => grÃ¼n aus
    for (int i = 0; i < 11; i++) {
        if (!(ext2_state & (1 << i))) {
            // T_iB gedrÃ¼ckt => grÃ¼n aus
            haltepunktsteuerung.setHaltepunktLED(i + 1, false);
        }
    }
}



# Datei: src\Haltepunktsteuerung.cpp

// src/Haltepunktsteuerung.cpp
#include "Haltepunktsteuerung.h"
#include "StateManager.h"
#include <Wire.h>
#include <Arduino.h>

// Dieses Array definiert die grÃ¼nen LEDs der Haltepunkte fÃ¼r STATE_C bzw. STATE_D.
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
    // Schreibe zurÃ¼ck
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(state));
    Wire.write(highByte(state));
    Wire.endTransmission();
}

// Liest 16 Bits vom gewÃ¼nschten Extender
uint16_t Haltepunktsteuerung::readExtender(uint8_t addr) {
    Wire.requestFrom(addr, (uint8_t)2);
    if (Wire.available() >= 2) {
        uint8_t l = Wire.read();
        uint8_t h = Wire.read();
        return (h << 8) | l;
    }
    return 0xEEEE; // Fehler, eindeutigen Wert zurÃ¼ckgeben
}



# Datei: src\main.cpp

// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "ButtonHandler.h"
#include "StartupManager.h"

// Instanzen
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;
StateManager stateManager(weichensteuerung, haltepunktsteuerung);
ButtonHandler buttonHandler(stateManager, haltepunktsteuerung);
StartupManager startupManager;

// Timer fÃ¼r Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

// main.cpp
void setup() {
    Serial.begin(115200);
    Serial.println(F("=== SYSTEM START ==="));  // Klar erkennbare Markierung
    
    // Debug nach jedem wichtigen Schritt
    Serial.println(F("1. Initialisiere Pins"));
    PinConfig::initializePins();
    
    Serial.println(F("2. Starte I2C"));
    Wire.begin();
    
    Serial.println(F("3. Initialisiere Expander"));
    PinConfig::initializeExpanders();

    Serial.println(F("4. Starte LED-Sequenz"));
    startupManager.startSequence();

    Serial.println(F("5. Setze Grundzustand C"));
    stateManager.setState(SystemState::STATE_C);

    Serial.println(F("=== SYSTEM BEREIT ==="));
}
void loop() {
    // 1) Schau, ob ein neuer Zustand angefordert wird
    SystemState newState = buttonHandler.handleButtons();
    if (newState != stateManager.getCurrentState()) {
        // Zustand aktualisieren
        stateManager.setState(newState);
        delay(10); // Kurze Pause
    }

    // 2) Haltepunkte (T_1Aâ€“T_11A, T_1Bâ€“T_11B) verarbeiten
    buttonHandler.handleHaltepunktButtons(); // Aufruf der neuen Funktion im ButtonHandler

    // 3) Weichen updaten (Impulsdauer)
    weichensteuerung.update();

    // 4) Debug (I2C etc.)
    unsigned long now = millis();
    if (now - lastDebugTime >= debugInterval) {
        lastDebugTime = now;
        // Optional: Debug-Infos z. B. I2C-Status, aktueller State
        Serial.print(F("Aktueller State: "));
        Serial.println(stateManager.getStateName());
    }
}



# Datei: src\PinConfig.cpp

// src/PinConfig.cpp
#include "PinConfig.h"
#include <string.h>
#include <Arduino.h>
#include <Wire.h>

// Definition der Pins
Pin PinConfig::pins[PinConfig::TOTAL_PINS] = {
    // ----------------------------
    // RP2040 Taster (Inputs, Pull-up) - 6 Pins
    // ----------------------------
    Pin(0,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_C",   "Taster Grundzustand"),
    Pin(1,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D",   "Taster Betriebszustand"),
    Pin(2,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D1",  "Taster Fahrstrasse D1"),
    Pin(3,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D2",  "Taster Fahrstrasse D2"),
    Pin(4,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D3",  "Taster Fahrstrasse D3"),
    Pin(5,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D4",  "Taster Fahrstrasse D4"),

    // ----------------------------
    // RP2040 Relais (Ausgaenge) - 16 Pins
    // ----------------------------
    Pin(6,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL1",  "Relais Fahrspannungsumschaltung"),
    Pin(7,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL2",  "Relais Richtungsumschaltung"),

    Pin(8,  DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1â†‘", "Relais Weiche 1 Abzweig"),
    Pin(9,  DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1â†’", "Relais Weiche 1 Geradeaus"),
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

    // ----------------------------
    // RP2040 Status-LEDs (Ausgaenge) - 2 Pins
    // ----------------------------
    Pin(22, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_C", "LED Grundzustand"),
    Pin(23, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_D", "LED Betriebszustand"),

    // ----------------------------
    // Extender 1 (0x20) - Haltepunkt-Taster A (Inputs) - 11 Pins
    // ----------------------------
    Pin(1,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_1A",  "Taster Haltepunkt 1A"),
    Pin(2,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_2A",  "Taster Haltepunkt 2A"),
    Pin(3,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_3A",  "Taster Haltepunkt 3A"),
    Pin(4,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_4A",  "Taster Haltepunkt 4A"),
    Pin(5,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_5A",  "Taster Haltepunkt 5A"),
    Pin(6,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_6A",  "Taster Haltepunkt 6A"),
    Pin(7,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_7A",  "Taster Haltepunkt 7A"),
    Pin(8,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_8A",  "Taster Haltepunkt 8A"),
    Pin(9,  DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_9A",  "Taster Haltepunkt 9A"),
    Pin(10, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_10A", "Taster Haltepunkt 10A"),
    Pin(11, DeviceType::EXTENDER, 0x20, PinGroup::STOP_POINTS, false, "T_11A", "Taster Haltepunkt 11A"),

    // ----------------------------
    // Extender 2 (0x21) - Haltepunkt-Taster B (Inputs) - 11 Pins
    // ----------------------------
    Pin(1,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_1B",  "Taster Haltepunkt 1B"),
    Pin(2,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_2B",  "Taster Haltepunkt 2B"),
    Pin(3,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_3B",  "Taster Haltepunkt 3B"),
    Pin(4,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_4B",  "Taster Haltepunkt 4B"),
    Pin(5,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_5B",  "Taster Haltepunkt 5B"),
    Pin(6,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_6B",  "Taster Haltepunkt 6B"),
    Pin(7,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_7B",  "Taster Haltepunkt 7B"),
    Pin(8,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_8B",  "Taster Haltepunkt 8B"),
    Pin(9,  DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_9B",  "Taster Haltepunkt 9B"),
    Pin(10, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_10B", "Taster Haltepunkt 10B"),
    Pin(11, DeviceType::EXTENDER, 0x21, PinGroup::STOP_POINTS, false, "T_11B", "Taster Haltepunkt 11B"),

    // ----------------------------
    // Extender 3 (0x22) - LEDs (Ausgaenge, active LOW) - 15 Pins
    // ----------------------------
    Pin(1,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_1A",   "LED Haltepunkt 1A"),
    Pin(2,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_2A",   "LED Haltepunkt 2A"),
    Pin(3,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_3A",   "LED Haltepunkt 3A"),
    Pin(4,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_4A",   "LED Haltepunkt 4A"),
    Pin(5,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_5A",   "LED Haltepunkt 5A"),
    Pin(6,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_6A",   "LED Haltepunkt 6A"),
    Pin(7,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_7A",   "LED Haltepunkt 7A"),
    Pin(8,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_8A",   "LED Haltepunkt 8A"),
    Pin(9,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_9A",   "LED Haltepunkt 9A"),
    Pin(10, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_10A",  "LED Haltepunkt 10A"),
    Pin(11, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_11A",  "LED Haltepunkt 11A"),
    Pin(12, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D1",   "LED Fahrstrasse D1"),
    Pin(13, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D2",   "LED Fahrstrasse D2"),
    Pin(14, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D3",   "LED Fahrstrasse D3"),
    Pin(15, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D4",   "LED Fahrstrasse D4")
};

void PinConfig::initializePins() {
    setupPinModes();
}

void PinConfig::initializeExpanders() {
    setupExpandersInternal();
}

// Setup aller RP2040-Pins
void PinConfig::setupPinModes() {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        Pin currentPin = pins[i];
        if (currentPin.deviceType == DeviceType::RP2040) {
            if (currentPin.isOutput) {
                pinMode(currentPin.number, OUTPUT);
                
                // Unterscheidung nach Gruppe
                if (currentPin.group == PinGroup::SWITCHES) {
                    // Weichenrelais starten mit LOW (inaktiv)
                    digitalWrite(currentPin.number, LOW);
                } else {
                    // LEDs und andere AusgÃ¤nge bleiben active LOW
                    digitalWrite(currentPin.number, HIGH);
                }
            } else {
                // EingÃ¤nge (Taster) bleiben unverÃ¤ndert
                pinMode(currentPin.number, INPUT_PULLUP);
            }
        }
    }
}

// Setup der I/O-Expanders (alle AusgÃ¤nge auf HIGH = LEDs aus, Inputs per Pull-up)
void PinConfig::setupExpandersInternal() {
    uint16_t defaultHigh = 0xFFFF;

    // Extender 1 (0x20) - Haltepunkt-Taster A
    Wire.beginTransmission(0x20);
    Wire.write(lowByte(defaultHigh));
    Wire.write(highByte(defaultHigh));
    Wire.endTransmission();
    delay(5);

    // Extender 2 (0x21) - Haltepunkt-Taster B
    Wire.beginTransmission(0x21);
    Wire.write(lowByte(defaultHigh));
    Wire.write(highByte(defaultHigh));
    Wire.endTransmission();
    delay(5);

    // Extender 3 (0x22) - LEDs
    Wire.beginTransmission(0x22);
    Wire.write(lowByte(defaultHigh));
    Wire.write(highByte(defaultHigh));
    Wire.endTransmission();
    delay(5);
}

// PrÃ¼fen, ob Taster gedrÃ¼ckt (aktiv LOW)
bool PinConfig::isButtonPressed(const char* name) {
    const Pin* pin = getPinByName(name);
    if (!pin) {
        Serial.print(F("Error: Pin "));
        Serial.print(name);
        Serial.println(F(" not found!"));
        return false;
    }

    if (pin->deviceType == DeviceType::RP2040) {
        // Direkt am RP2040
        return (digitalRead(pin->number) == LOW);
    } else {
        // Am Extender
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2);
        if (Wire.available() < 2) {
            Serial.print(F("Error: Could not read from I2C address 0x"));
            Serial.println(pin->extenderAddress, HEX);
            return false;
        }
        uint16_t state = Wire.read() | (Wire.read() << 8);

        // Aktiv LOW -> Bit = 0 => gedrÃ¼ckt
        return ((state & (1 << (pin->number - 1))) == 0);
    }
}

// LEDs (active LOW) setzen
void PinConfig::setLED(const char* name, bool state) {
    const Pin* pin = getPinByName(name);
    if (!pin) {
        Serial.print(F("Error: LED "));
        Serial.print(name);
        Serial.println(F(" not found!"));
        return;
    }

    if (!pin->isOutput) {
        Serial.print(F("Error: Pin "));
        Serial.print(name);
        Serial.println(F(" is not an output!"));
        return;
    }

    if (pin->deviceType == DeviceType::RP2040) {
        // active LOW => true => digitalWrite LOW
        digitalWrite(pin->number, state ? LOW : HIGH);
    } else {
        // Extender
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2);
        uint16_t extState = 0xFFFF;
        if (Wire.available() >= 2) {
            extState = Wire.read() | (Wire.read() << 8);
        }
        if (state) {
            extState &= ~(1 << (pin->number - 1));
        } else {
            extState |= (1 << (pin->number - 1));
        }
        Wire.beginTransmission(pin->extenderAddress);
        Wire.write(lowByte(extState));
        Wire.write(highByte(extState));
        Wire.endTransmission();
        delay(2); // kleine Pause
    }
}

// Hilfsfunktion: Pin nach Name suchen
const Pin* PinConfig::getPinByName(const char* name) {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        if (strcmp(pins[i].name, name) == 0) {
            return &pins[i];
        }
    }
    return nullptr;
}



# Datei: src\StartupManager.cpp

// src/StartupManager.cpp
#include "StartupManager.h"
#include <Wire.h>
#include <Arduino.h>

StartupManager::StartupManager() {}

void StartupManager::startSequence() {
    Serial.println(F("Starte LED Test-Sequenz..."));

    // Liste aller LED-Namen zur Startsequenz
    const char* ledNames[] = {
        "L_C", "L_D",
        "L_1A", "L_2A", "L_3A", "L_4A", "L_5A",
        "L_6A", "L_7A", "L_8A", "L_9A", "L_10A",
        "L_11A", "L_D1", "L_D2", "L_D3", "L_D4"
    };
    const int totalLEDs = sizeof(ledNames) / sizeof(ledNames[0]);

    // Einzeln durchschalten
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);  // LED einschalten (active LOW)
        delay(100);
        PinConfig::setLED(ledNames[i], false); // LED ausschalten
        delay(50);
    }

    // Alle LEDs blinken zweimal zur BestÃ¤tigung
    for (int blink = 0; blink < 2; blink++) {
        // Alle an
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], true);
        }
        delay(200);
        // Alle aus
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], false);
        }
        delay(200);
    }

    Serial.println(F("LED Test-Sequenz abgeschlossen."));
}



# Datei: src\StateManager.cpp

#include "StateManager.h"
#include "Haltepunktsteuerung.h"
#include "Weichensteuerung.h"
#include "PinConfig.h"

// Konstruktor
StateManager::StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung)
    : currentState(SystemState::STATE_C), weichensteuerung(weichensteuerung), haltepunktsteuerung(haltepunktsteuerung) {}

// Getter fÃ¼r den aktuellen Zustand
SystemState StateManager::getCurrentState() const {
    return currentState;
}

// Setter fÃ¼r den Zustand
void StateManager::setState(SystemState newState) {
    currentState = newState;
    setFullState(newState);
}

// Gibt den Namen des aktuellen Zustands als String zurÃ¼ck
const char* StateManager::getStateName() const {
    switch (currentState) {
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

// VollstÃ¤ndige Status-Umsetzung bei Zustandwechsel
void StateManager::setFullState(SystemState newState) {
    // Alle relevanten LEDs ausschalten
    PinConfig::setLED("L_C",  false);
    PinConfig::setLED("L_D",  false);
    PinConfig::setLED("L_D1", false);
    PinConfig::setLED("L_D2", false);
    PinConfig::setLED("L_D3", false);
    PinConfig::setLED("L_D4", false);

    // Zustand setzen
    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setLED("L_C", true); // LED C an
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
            break;

        case SystemState::STATE_D:
            PinConfig::setLED("L_D", true); // LED D an
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D);
            break;

        case SystemState::STATE_D1:
            PinConfig::setLED("L_D1", true);
            weichensteuerung.setFahrstrasseD1();
            break;

        case SystemState::STATE_D2:
            PinConfig::setLED("L_D2", true);
            weichensteuerung.setFahrstrasseD2();
            break;

        case SystemState::STATE_D3:
            PinConfig::setLED("L_D3", true);
            weichensteuerung.setFahrstrasseD3();
            break;

        case SystemState::STATE_D4:
            PinConfig::setLED("L_D4", true);
            weichensteuerung.setFahrstrasseD4();
            break;

        default:
            break;
    }
}



# Datei: src\Utilities.cpp

// src/Utilities.cpp
#include "Utilities.h"
#include <Arduino.h>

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

void Utilities::handleError(const char* errorMessage) {
    Serial.print(F("FEHLER: "));
    Serial.println(errorMessage);
    // Statt Endlosschleife nur Logging
    // System kann weiterlaufen
}



# Datei: src\Weichensteuerung.cpp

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

// Update: Wird regelmÃ¤ssig im loop() aufgerufen
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // PrÃ¼fen, ob die Impulsdauer abgelaufen ist
            if (currentMillis - weichenStatus[i].startTime >= 1000) {
                uint8_t abzweigPin = 8 + i * 2;
                uint8_t geradeausPin = 9 + i * 2;
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;

                // Relais zurÃ¼ck auf HIGH = inaktiv
                digitalWrite(pin, HIGH);
                weichenStatus[i].aktiv = false;

                // Debug - AUSKOMMENTIERT FÃœR DEN ECHTBETRIEB
                // Serial.print("Weiche ");
                // Serial.print(i + 1);
                // Serial.println(": Impuls beendet (Relais auf HIGH).");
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

// Funktion zum Setzen einer Weiche (abzweig = true => â†‘)
void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (weichenNr < 1 || weichenNr > 7) return;

    int index = weichenNr - 1;
    if (weichenStatus[index].aktiv) {
        // Debug - AUSKOMMENTIERT FÃœR DEN ECHTBETRIEB
        // Serial.print("Weiche ");
        // Serial.print(weichenNr);
        // Serial.println(" ist bereits aktiv.");
        return;
    }

    uint8_t abzweigPin = 8 + index * 2;
    uint8_t geradeausPin = 9 + index * 2;
    uint8_t pin = abzweig ? abzweigPin : geradeausPin;

    // Relais-Impuls starten (LOW)
    digitalWrite(pin, LOW);
    weichenStatus[index].schalten = true;
    weichenStatus[index].abzweig = abzweig;
    weichenStatus[index].startTime = millis();
    weichenStatus[index].aktiv = true;

    // Debug - AUSKOMMENTIERT FÃœR DEN ECHTBETRIEB
    // Serial.print("Weiche ");
    // Serial.print(weichenNr);
    // Serial.print(" geschaltet auf ");
    // Serial.println(abzweig ? "Abzweig (LOW)" : "Geradeaus (LOW)");
}

// Fahrstrasse setzen => Weichen gemÃ¤ss Matrix
void Weichensteuerung::setFahrstrasse(SystemState fahrstrasse) {
    // Hier setzt du die Weichen basierend auf der gewÃ¼nschten Fahrstrasse
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            setWeiche(1, true);    // W1â†‘
            setWeiche(2, false);   // W2â†’
            setWeiche(3, false);   // W3â†’
            setWeiche(4, true);    // W4â†‘
            setWeiche(5, false);   // W5â†’
            setWeiche(6, true);    // W6â†‘
            setWeiche(7, false);   // W7â†’
            break;

        case SystemState::STATE_D2:
            setWeiche(1, true);    // W1â†‘
            setWeiche(2, true);    // W2â†‘
            setWeiche(3, false);   // W3â†’
            setWeiche(4, true);    // W4â†‘
            setWeiche(5, false);   // W5â†’
            setWeiche(6, true);    // W6â†‘
            setWeiche(7, false);   // W7â†’
            break;

        case SystemState::STATE_D3:
            setWeiche(1, true);    // W1â†‘
            setWeiche(2, false);   // W2â†’
            setWeiche(3, false);   // W3â†’
            setWeiche(4, true);    // W4â†‘
            setWeiche(5, false);   // W5â†’
            setWeiche(6, false);   // W6â†’
            setWeiche(7, false);   // W7â†’
            break;

        case SystemState::STATE_D4:
            setWeiche(1, true);    // W1â†‘
            setWeiche(2, false);   // W2â†’
            setWeiche(3, false);   // W3â†’
            setWeiche(4, true);    // W4â†‘
            setWeiche(5, false);   // W5â†’
            setWeiche(6, false);   // W6â†’
            setWeiche(7, true);    // W7â†‘
            break;

        default:
            break;
    }
}



# Datei: include\ButtonHandler.h

#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

// Forward declarations
class StateManager;
class Haltepunktsteuerung;
enum class SystemState;

class ButtonHandler {
public:
    ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung);
    SystemState handleButtons();
    void handleHaltepunktButtons();

private:
    StateManager& stateManager;
    Haltepunktsteuerung& haltepunktsteuerung;
};

#endif // BUTTONHANDLER_H



# Datei: include\Haltepunktsteuerung.h

#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// Forward declaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();
    void setHaltepunkte(SystemState state);
    uint16_t readExtender(uint8_t addr);
    void setHaltepunktLED(uint8_t pin, bool aktiv);

private:
    static bool haltepunkteZustaende[2][11];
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

private:
    // Anzahl der Pins
    static const uint8_t TOTAL_PINS = 61; // RP2040 + Extender1 + Extender2 + Extender3

    // Array der Pins
    static Pin pins[TOTAL_PINS];

    // Hilfsfunktionen
    static const Pin* getPinByName(const char* name);

    // Private Setup-Funktionen
    static void setupPinModes();
    static void setupExpandersInternal();
};

#endif // PINCONFIG_H



# Datei: include\StartupManager.h

#ifndef STARTUPMANAGER_H
#define STARTUPMANAGER_H

#include <Arduino.h>
#include "PinConfig.h"

class StartupManager {
public:
    StartupManager();
    void startSequence();  // Nur noch diese eine Ã¶ffentliche Methode

private:
    // Keine privaten Methoden mehr nÃ¶tig, alles in startSequence()
};

#endif // STARTUPMANAGER_H



# Datei: include\StateManager.h

#ifndef STATEMANAGER_H
#define STATEMANAGER_H

// Forward declarations
class Weichensteuerung;
class Haltepunktsteuerung;

// Enum fÃ¼r SystemzustÃ¤nde
enum class SystemState {
    STATE_C,    // Grundzustand
    STATE_D,    // Betriebszustand
    STATE_D1,   // Fahrstrasse 1
    STATE_D2,    // Fahrstrasse 2
    STATE_D3,    // Fahrstrasse 3
    STATE_D4    // Fahrstrasse 4
};

// Klasse zur Verwaltung der SystemzustÃ¤nde
class StateManager {
public:
    StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung);
    SystemState getCurrentState() const;
    void setState(SystemState newState);
    const char* getStateName() const;

private:
    SystemState currentState;
    Weichensteuerung& weichensteuerung;
    Haltepunktsteuerung& haltepunktsteuerung;

    void setFullState(SystemState newState);
};

#endif // STATEMANAGER_H



# Datei: include\SystemState.h

// include/SystemState.h
#ifndef SYSTEMSTATE_H
#define SYSTEMSTATE_H

// Enum fÃ¼r SystemzustÃ¤nde
enum class SystemState {
    STATE_C,    // Grundzustand
    STATE_D,    // Betriebszustand
    STATE_D1,   // Fahrstrasse 1
    STATE_D2,   // Fahrstrasse 2
    STATE_D3,   // Fahrstrasse 3
    STATE_D4    // Fahrstrasse 4
};

#endif // SYSTEMSTATE_H



# Datei: include\Utilities.h

#ifndef UTILITIES_H
#define UTILITIES_H

#include <Arduino.h>

class Utilities {
public:
    // Debounce-Funktion fÃ¼r Taster
    static bool debounceButton(bool currentState, bool& lastState, 
                             unsigned long& lastDebounceTime, 
                             unsigned long debounceDelay);

    // Fehlerbehandlung - jetzt nur noch Logging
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



