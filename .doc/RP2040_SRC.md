# Datei: src\ButtonHandler.cpp

// src/ButtonHandler.cpp

#include "ButtonHandler.h"
#include "PinConfig.h"
#include "StateManager.h"
#include "Haltepunktsteuerung.h"
#include <Arduino.h> // FÃ¼r Serial-Ausgaben
#include <Bounce2.h> // FÃ¼r Debouncing

ButtonHandler::ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung)
    : stateManager(stateManager), haltepunktsteuerung(haltepunktsteuerung), lastButtonPressed("None") {
    initializeBounces();
}

void ButtonHandler::initializeBounces() {
    // Initialisiere Bounce-Objekte fÃ¼r jede Haupttaste
    const Pin* pinT_C = PinConfig::getPinByName("T_C");
    if(pinT_C) {
        bounceT_C.attach(pinT_C->number, INPUT_PULLUP);
        bounceT_C.interval(50); // Debounce-Intervall in ms
    } else {
        Serial.println(F("Error: Pin T_C nicht gefunden!"));
    }

    const Pin* pinT_D = PinConfig::getPinByName("T_D");
    if(pinT_D) {
        bounceT_D.attach(pinT_D->number, INPUT_PULLUP);
        bounceT_D.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D nicht gefunden!"));
    }

    const Pin* pinT_D1 = PinConfig::getPinByName("T_D1");
    if(pinT_D1) {
        bounceT_D1.attach(pinT_D1->number, INPUT_PULLUP);
        bounceT_D1.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D1 nicht gefunden!"));
    }

    const Pin* pinT_D2 = PinConfig::getPinByName("T_D2");
    if(pinT_D2) {
        bounceT_D2.attach(pinT_D2->number, INPUT_PULLUP);
        bounceT_D2.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D2 nicht gefunden!"));
    }

    const Pin* pinT_D3 = PinConfig::getPinByName("T_D3");
    if(pinT_D3) {
        bounceT_D3.attach(pinT_D3->number, INPUT_PULLUP);
        bounceT_D3.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D3 nicht gefunden!"));
    }

    const Pin* pinT_D4 = PinConfig::getPinByName("T_D4");
    if(pinT_D4) {
        bounceT_D4.attach(pinT_D4->number, INPUT_PULLUP);
        bounceT_D4.interval(50);
    } else {
        Serial.println(F("Error: Pin T_D4 nicht gefunden!"));
    }
}

SystemState ButtonHandler::handleMainButtons() {
    SystemState newState = SystemState::STATE_UNKNOWN;

    // Aktualisiere alle Bounce-Objekte
    bounceT_C.update();
    bounceT_D.update();
    bounceT_D1.update();
    bounceT_D2.update();
    bounceT_D3.update();
    bounceT_D4.update();

    // PrÃ¼fe jede Taste auf einen fallenden Flanke (Taste gedrÃ¼ckt)
    if (bounceT_C.fell()) { // Da INPUT_PULLUP, FALLING ist gedrÃ¼ckt
        lastButtonPressed = "T_C";
        newState = SystemState::STATE_C;
        Serial.println(F("[SystemState] Weichen durch Button C geschaltet."));
    }

    if (bounceT_D.fell()) {
        lastButtonPressed = "T_D";
        newState = SystemState::STATE_D;
        Serial.println(F("[SystemState] Weichen durch Button D geschaltet."));
    }

    if (bounceT_D1.fell()) {
        lastButtonPressed = "T_D1";
        newState = SystemState::STATE_D1;
        Serial.println(F("[SystemState] Weichen durch Button D1 geschaltet."));
    }

    if (bounceT_D2.fell()) {
        lastButtonPressed = "T_D2";
        newState = SystemState::STATE_D2;
        Serial.println(F("[SystemState] Weichen durch Button D2 geschaltet."));
    }

    if (bounceT_D3.fell()) {
        lastButtonPressed = "T_D3";
        newState = SystemState::STATE_D3;
        Serial.println(F("[SystemState] Weichen durch Button D3 geschaltet."));
    }

    if (bounceT_D4.fell()) {
        lastButtonPressed = "T_D4";
        newState = SystemState::STATE_D4;
        Serial.println(F("[SystemState] Weichen durch Button D4 geschaltet."));
    }

    return newState;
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
            lastButtonPressed = "T_" + String(i + 1) + "A";
        }
    }

    // Rote Taster B => grÃ¼n aus
    for (int i = 0; i < 11; i++) {
        if (!(ext2_state & (1 << i))) {
            // T_iB gedrÃ¼ckt => grÃ¼n aus
            haltepunktsteuerung.setHaltepunktLED(i + 1, false);
            lastButtonPressed = "T_" + String(i + 1) + "B";
        }
    }
}

const char* ButtonHandler::getLastButtonPressed() const {
    return lastButtonPressed.c_str(); // RÃ¼ckgabe des internen C-Strings von String
}



# Datei: src\Haltepunktsteuerung.cpp

// src/Haltepunktsteuerung.cpp

#include "Haltepunktsteuerung.h"
#include "SystemState.h"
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

// Variable zur Speicherung des letzten gedrÃ¼ckten Buttons
String lastButtonPress = "None";

// Variable zur Speicherung des aktuellen Systemzustands
SystemState currentSystemState = SystemState::STATE_UNKNOWN;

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
    currentSystemState = SystemState::STATE_C;

    Serial.println(F("=== SYSTEM BEREIT ==="));
}

void loop() {
    // 1) Schau, ob eine Haupttaste gedrÃ¼ckt wurde
    SystemState newState = buttonHandler.handleMainButtons();

    if (newState != SystemState::STATE_UNKNOWN && newState != currentSystemState) { // PrÃ¼fe, ob eine Aktion angefordert wurde und sich der Zustand geÃ¤ndert hat
        stateManager.setState(newState);
        currentSystemState = newState;
        // Aktualisiere die letzte Button-Press Variable
        lastButtonPress = buttonHandler.getLastButtonPressed();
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

        // Serial Output:
        // 1. Last I2C Input (lastButtonPress)
        // 2. Last switched pins (from weichensteuerung)

        // 1. Last I2C Input
        Serial.print(F("[I2C] Letzte Taste gedrÃ¼ckt: "));
        Serial.println(lastButtonPress);

        // 2. Last switched pins
        String switchedPinsInfo;
        weichensteuerung.getLastSwitchedPins(switchedPinsInfo);
        Serial.println(switchedPinsInfo);

        Serial.println(F("================================="));
    }
}



# Datei: src\PinConfig.cpp

// src/PinConfig.cpp

#include "PinConfig.h"
#include <string.h>
#include <Arduino.h>
#include <Wire.h>

// Definition der Pins
Pin PinConfig::pins[TOTAL_PINS] = {
    // ----------------------------
    // RP2040 Taster (Inputs, Pull-up) - 6 Pins
    // ----------------------------
    Pin(0,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_C",   "Taster Grundzustand"),
    Pin(1,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D",   "Taster Betriebszustand"),
    Pin(2,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D1",  "Taster FahrstraÃŸe D1"),
    Pin(3,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D2",  "Taster FahrstraÃŸe D2"),
    Pin(4,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D3",  "Taster FahrstraÃŸe D3"),
    Pin(5,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D4",  "Taster FahrstraÃŸe D4"),

    // ----------------------------
    // RP2040 Relais (AusgÃ¤nge) - 16 Pins
    // ----------------------------
    Pin(6,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL1",  "Relais Fahrspannungsumschaltung"),
    Pin(7,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL2",  "Relais Richtungsumschaltung"),

    // Weichen Relais (Abzweig und Geradeaus fÃ¼r 7 Weichen)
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
    // RP2040 Status-LEDs (AusgÃ¤nge) - 2 Pins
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
    // Extender 3 (0x22) - LEDs (AusgÃ¤nge, active LOW) - 15 Pins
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
    Pin(12, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D1",   "LED FahrstraÃŸe D1"),
    Pin(13, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D2",   "LED FahrstraÃŸe D2"),
    Pin(14, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D3",   "LED FahrstraÃŸe D3"),
    Pin(15, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D4",   "LED FahrstraÃŸe D4")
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
        Serial.println(F(" nicht gefunden!"));
        return false;
    }

    if (pin->deviceType == DeviceType::RP2040) {
        // Direkt am RP2040
        return (digitalRead(pin->number) == LOW);
    } else {
        // Am Extender
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2);
        if (Wire.available() < 2) {
            Serial.print(F("Error: Kann nicht von I2C-Adresse 0x"));
            Serial.print(pin->extenderAddress, HEX);
            Serial.println(F(" lesen."));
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
        Serial.println(F(" nicht gefunden!"));
        return;
    }

    if (!pin->isOutput) {
        Serial.print(F("Error: Pin "));
        Serial.print(name);
        Serial.println(F(" ist kein Ausgang!"));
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

// Methode zum Abrufen der Pin-Instanz anhand der Pin-Nummer (nur RP2040)
const Pin* PinConfig::getPinByNumber(uint8_t devicePinNumber) {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        if (pins[i].deviceType == DeviceType::RP2040 && pins[i].number == devicePinNumber) {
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

// src/StateManager.cpp

#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "PinConfig.h"
#include <Arduino.h> // FÃ¼r Serial-Ausgaben

// Konstruktor
StateManager::StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung)
    : weichensteuerung(weichensteuerung), haltepunktsteuerung(haltepunktsteuerung),
      fahrstrasseAktiv(false) {}

// Setter fÃ¼r den Zustand
void StateManager::setState(SystemState newState) {
    setFullState(newState);
}

// Setter fÃ¼r das FahrstraÃŸe-Aktivierungsflag
void StateManager::setFahrstrasseAktiv(bool aktiv) {
    fahrstrasseAktiv = aktiv;
}

// Getter fÃ¼r das FahrstraÃŸe-Aktivierungsflag
bool StateManager::isFahrstrasseAktiv() const {
    return fahrstrasseAktiv;
}

// VollstÃ¤ndige Status-Umsetzung bei Zustandwechsel oder Aktion
void StateManager::setFullState(SystemState newState) {
    // Nur bestimmte SystemStates beeinflussen die Status-LEDs
    bool affectsStatusLEDs = (newState == SystemState::STATE_C || newState == SystemState::STATE_D);

    if (affectsStatusLEDs) {
        // Alle relevanten LEDs ausschalten
        PinConfig::setLED("L_C",  false);
        PinConfig::setLED("L_D",  false);
    }

    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setLED("L_C", true); // LED C an
            weichensteuerung.setStateC();   // Weichen gemÃ¤ÃŸ Grundzustand schalten
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C); // Haltepunkte auf C setzen
            Serial.println(F("[SystemState] Weichen durch Button C geschaltet."));
            break;

        case SystemState::STATE_D:
            PinConfig::setLED("L_D", true); // LED D an
            weichensteuerung.setStateD();   // Weichen gemÃ¤ÃŸ Betriebszustand schalten
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D); // Haltepunkte auf D setzen
            Serial.println(F("[SystemState] Weichen durch Button D geschaltet."));
            break;

        case SystemState::STATE_D1:
            PinConfig::setLED("L_D1", true);
            weichensteuerung.setFahrstrasseD1();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D1); // Optional: Haltepunkte fÃ¼r FahrstraÃŸe D1
            Serial.println(F("[SystemState] FahrstraÃŸe D1 aktiviert."));
            break;

        case SystemState::STATE_D2:
            PinConfig::setLED("L_D2", true);
            weichensteuerung.setFahrstrasseD2();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D2); // Optional: Haltepunkte fÃ¼r FahrstraÃŸe D2
            Serial.println(F("[SystemState] FahrstraÃŸe D2 aktiviert."));
            break;

        case SystemState::STATE_D3:
            PinConfig::setLED("L_D3", true);
            weichensteuerung.setFahrstrasseD3();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D3); // Optional: Haltepunkte fÃ¼r FahrstraÃŸe D3
            Serial.println(F("[SystemState] FahrstraÃŸe D3 aktiviert."));
            break;

        case SystemState::STATE_D4:
            PinConfig::setLED("L_D4", true);
            weichensteuerung.setFahrstrasseD4();
            setFahrstrasseAktiv(true);
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D4); // Optional: Haltepunkte fÃ¼r FahrstraÃŸe D4
            Serial.println(F("[SystemState] FahrstraÃŸe D4 aktiviert."));
            break;

        case SystemState::STATE_UNKNOWN:
            // Keine Aktion erforderlich
            break;

        default:
            // Keine Aktion fÃ¼r unbekannte ZustÃ¤nde
            break;
    }
}



# Datei: src\Utilities.cpp

// src/Utilities.cpp
#include "Utilities.h"
#include <Arduino.h>

bool Utilities::debounceButton(bool currentState, bool& lastState, 
                               unsigned long& lastDebounceTime, 
                               unsigned long debounceDelay) {
    bool debounced = false;
    unsigned long currentTime = millis();

    if (currentState != lastState) {
        lastDebounceTime = currentTime;
    }

    if ((currentTime - lastDebounceTime) > debounceDelay) {
        if (currentState != lastState) {
            lastState = currentState;
            debounced = true;
        }
    }

    return debounced;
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
        weichenStatus[i].currentDirection = false; // Initiale Richtung: Geradeaus (false)
    }
    // Initialize switchedPinLog
    for(int i = 0; i < MAX_LOG_SIZE; i++) {
        switchedPinLog[i] = "";
    }
}

// Update-Methode: Wird regelmÃ¤ÃŸig im loop() aufgerufen
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // PrÃ¼fen, ob die Impulsdauer abgelaufen ist
            if (currentMillis - weichenStatus[i].startTime >= 1000) { // 1 Sekunde
                uint8_t abzweigPin = 8 + i * 2;
                uint8_t geradeausPin = 9 + i * 2;
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;

                // Relais zurÃ¼ck auf LOW = inaktiv
                digitalWrite(pin, LOW);
                weichenStatus[i].aktiv = false;

                // Aktualisiere die aktuelle Richtung
                weichenStatus[i].currentDirection = weichenStatus[i].abzweig;

                // Optional: Debug-Ausgabe
                // Serial.print("Weiche ");
                // Serial.print(i + 1);
                // Serial.println(": Impuls beendet (Relais auf LOW).");
            }
        }
    }
}

// Methoden zur FahrstraÃŸe
void Weichensteuerung::setFahrstrasseD1() {
    setFahrstrasse(SystemState::STATE_D1);
}

void Weichensteuerung::setFahrstrasseD2() {
    setFahrstrasse(SystemState::STATE_D2);
}

void Weichensteuerung::setFahrstrasseD3() {
    setFahrstrasse(SystemState::STATE_D3);
}

void Weichensteuerung::setFahrstrasseD4() {
    setFahrstrasse(SystemState::STATE_D4);
}

// Methoden zur Handhabung von Button C und D
void Weichensteuerung::setStateC() {
    // Grundzustand (T_C)
    // Alle sieben Weichen werden explizit gesetzt

    setWeicheIfNeeded(1, false);  // W1â†’
    setWeicheIfNeeded(2, false);  // W2â†’
    setWeicheIfNeeded(3, false);  // W3â†’
    setWeicheIfNeeded(4, false);  // W4â†’
    setWeicheIfNeeded(5, false);  // W5â†’
    setWeicheIfNeeded(6, true);   // W6â†‘ (Abzweig)
    setWeicheIfNeeded(7, false);  // W7â†’

    Serial.println(F("[Weichensteuerung] Grundzustand C gesetzt."));
}

void Weichensteuerung::setStateD() {
    // Betriebszustand (T_D)
    // Alle sieben Weichen werden explizit gesetzt

    setWeicheIfNeeded(1, true);   // W1â†‘ (Abzweig)
    setWeicheIfNeeded(2, false);  // W2â†’
    setWeicheIfNeeded(3, true);   // W3â†‘ (Abzweig)
    setWeicheIfNeeded(4, true);   // W4â†‘ (Abzweig)
    setWeicheIfNeeded(5, false);  // W5â†’
    setWeicheIfNeeded(6, true);   // W6â†‘ (Abzweig)
    setWeicheIfNeeded(7, false);  // W7â†’

    Serial.println(F("[Weichensteuerung] Betriebszustand D gesetzt."));
}

// Funktion zum Setzen einer FahrstraÃŸe basierend auf dem SystemState
void Weichensteuerung::setFahrstrasse(SystemState fahrstrasse) {
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            // FahrstraÃŸe D1
            // Alle sieben Weichen werden explizit gesetzt
            setWeicheIfNeeded(1, true);   // W1â†‘ (Abzweig)
            setWeicheIfNeeded(2, false);  // W2â†’
            setWeicheIfNeeded(3, false);  // W3â†’
            setWeicheIfNeeded(4, true);   // W4â†‘ (Abzweig)
            setWeicheIfNeeded(5, false);  // W5â†’
            setWeicheIfNeeded(6, false);  // W6â†’
            setWeicheIfNeeded(7, false);  // W7â†’
            Serial.println(F("[Weichensteuerung] FahrstraÃŸe D1 gesetzt."));
            break;

        case SystemState::STATE_D2:
            // FahrstraÃŸe D2
            setWeicheIfNeeded(1, true);   // W1â†‘ (Abzweig)
            setWeicheIfNeeded(2, true);   // W2â†‘ (Abzweig)
            setWeicheIfNeeded(3, false);  // W3â†’
            setWeicheIfNeeded(4, true);   // W4â†‘ (Abzweig)
            setWeicheIfNeeded(5, false);  // W5â†’
            setWeicheIfNeeded(6, false);  // W6â†’
            setWeicheIfNeeded(7, false);  // W7â†’
            Serial.println(F("[Weichensteuerung] FahrstraÃŸe D2 gesetzt."));
            break;

        case SystemState::STATE_D3:
            // FahrstraÃŸe D3
            setWeicheIfNeeded(1, true);   // W1â†‘ (Abzweig)
            setWeicheIfNeeded(2, false);  // W2â†’
            setWeicheIfNeeded(3, false);  // W3â†’
            setWeicheIfNeeded(4, true);   // W4â†‘ (Abzweig)
            setWeicheIfNeeded(5, false);  // W5â†’
            setWeicheIfNeeded(6, false);  // W6â†’
            setWeicheIfNeeded(7, false);  // W7â†’
            Serial.println(F("[Weichensteuerung] FahrstraÃŸe D3 gesetzt."));
            break;

        case SystemState::STATE_D4:
            // FahrstraÃŸe D4
            setWeicheIfNeeded(1, true);   // W1â†‘ (Abzweig)
            setWeicheIfNeeded(2, false);  // W2â†’
            setWeicheIfNeeded(3, false);  // W3â†’
            setWeicheIfNeeded(4, true);   // W4â†‘ (Abzweig)
            setWeicheIfNeeded(5, false);  // W5â†’
            setWeicheIfNeeded(6, false);  // W6â†’
            setWeicheIfNeeded(7, true);   // W7â†‘ (Abzweig)
            Serial.println(F("[Weichensteuerung] FahrstraÃŸe D4 gesetzt."));
            break;

        default:
            // Unbekannter Zustand, keine Aktion
            Serial.println(F("[Weichensteuerung] Unbekannter FahrstraÃŸen-Zustand."));
            break;
    }
}

// Funktion zum Setzen einer Weiche, nur wenn die gewÃ¼nschte Richtung anders ist als die aktuelle
void Weichensteuerung::setWeicheIfNeeded(uint8_t weichenNr, bool desiredAbzweig) {
    if (weichenNr < 1 || weichenNr > 7) return;

    int index = weichenNr - 1;

    // PrÃ¼fen, ob die aktuelle Richtung bereits die gewÃ¼nschte ist
    if (weichenStatus[index].currentDirection == desiredAbzweig) {
        // Keine Ã„nderung erforderlich
        return;
    }

    // Setze die Weiche
    setWeiche(weichenNr, desiredAbzweig);
}

// Funktion zum Setzen einer Weiche
void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (weichenNr < 1 || weichenNr > 7) return;

    int index = weichenNr - 1;
    if (weichenStatus[index].aktiv) {
        // Weiche ist bereits aktiv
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

    // Log the switched pin
    String pinNameStr = "R_W" + String(weichenNr) + (abzweig ? "â†‘" : "â†’");
    const char* pinName = pinNameStr.c_str();
    logSwitchedPin(pinName);

    // Optional: Debug-Ausgabe
    // Serial.print("Weiche ");
    // Serial.print(weichenNr);
    // Serial.print(" geschaltet auf ");
    // Serial.println(abzweig ? "Abzweig (HIGH)" : "Geradeaus (HIGH)");
}

// Protokolliert die zuletzt geschalteten Pins
void Weichensteuerung::logSwitchedPin(const char* pinName) {
    if (logIndex < MAX_LOG_SIZE) {
        switchedPinLog[logIndex++] = String(pinName);
    } else {
        // Verschiebe das Array nach links, um Platz zu schaffen
        for(int i = 1; i < MAX_LOG_SIZE; i++) {
            switchedPinLog[i-1] = switchedPinLog[i];
        }
        switchedPinLog[MAX_LOG_SIZE-1] = String(pinName);
    }
}

// Gibt die letzten geschalteten Pins als String zurÃ¼ck
void Weichensteuerung::getLastSwitchedPins(String& output) const {
    output = "[Weichen] Letzte geschaltete Pins: ";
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



# Datei: include\ButtonHandler.h

// include/ButtonHandler.h
#ifndef BUTTONHANDLER_H
#define BUTTONHANDLER_H

#include <Arduino.h>
#include "SystemState.h"
#include <Bounce2.h>          // HinzugefÃ¼gt fÃ¼r Debouncing

// VorwÃ¤rtsdeklarationen
class StateManager;
class Haltepunktsteuerung;

class ButtonHandler {
public:
    ButtonHandler(StateManager& stateManager, Haltepunktsteuerung& haltepunktsteuerung);

    // Verarbeitet gedrÃ¼ckte Haupttasten und gibt den entsprechenden Zustand zurÃ¼ck
    SystemState handleMainButtons();

    // Verarbeitet die Haltepunkt-Taster (T_1Aâ€“T_11B)
    void handleHaltepunktButtons();

    // Gibt den zuletzt gedrÃ¼ckten Button zurÃ¼ck
    const char* getLastButtonPressed() const;

private:
    StateManager& stateManager;
    Haltepunktsteuerung& haltepunktsteuerung;
    String lastButtonPressed; // Ã„ndert von const char* zu String

    // Bounce-Instanzen fÃ¼r Haupttasten
    Bounce bounceT_C;
    Bounce bounceT_D;
    Bounce bounceT_D1;
    Bounce bounceT_D2;
    Bounce bounceT_D3;
    Bounce bounceT_D4;

    // Initialisierungsfunktion fÃ¼r Bounce-Objekte
    void initializeBounces();
};

#endif // BUTTONHANDLER_H



# Datei: include\Haltepunktsteuerung.h

// include/Haltepunktsteuerung.h
#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"

// Forward declaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    // Setzt die Haltepunkte basierend auf dem Zustand
    void setHaltepunkte(SystemState state);

    // Liest den Zustand eines Expanders
    uint16_t readExtender(uint8_t addr);

    // Setzt eine Haltepunkt-LED (active LOW)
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

    // Methode zum Abrufen der Pin-Instanz anhand der Pin-Nummer (nur RP2040)
    static const Pin* getPinByNumber(uint8_t devicePinNumber);

    // Methode zum Abrufen der Pin-Instanz anhand des Namens
    static const Pin* getPinByName(const char* name);

private:
    // Anzahl der Pins
    static const uint8_t TOTAL_PINS = 61; // RP2040 + Extender1 + Extender2 + Extender3

    // Array der Pins
    static Pin pins[TOTAL_PINS];

    // Hilfsfunktionen
    // Keine weitere Ã„nderung notwendig
    static void setupPinModes();
    static void setupExpandersInternal();
};

#endif // PINCONFIG_H



# Datei: include\StartupManager.h

// include/StartupManager.h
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

// include/StateManager.h
#ifndef STATEMANAGER_H
#define STATEMANAGER_H

#include "SystemState.h"

// VorwÃ¤rtsdeklarationen
class Weichensteuerung;
class Haltepunktsteuerung;

// Klasse zur Verwaltung der SystemzustÃ¤nde
class StateManager {
public:
    StateManager(Weichensteuerung& weichensteuerung, Haltepunktsteuerung& haltepunktsteuerung);

    // Setzt den Zustand basierend auf dem gedrÃ¼ckten Button
    void setState(SystemState newState);

    // Methoden zur Verwaltung der FahrstraÃŸe-Aktivierung
    void setFahrstrasseAktiv(bool aktiv);
    bool isFahrstrasseAktiv() const;

private:
    Weichensteuerung& weichensteuerung;
    Haltepunktsteuerung& haltepunktsteuerung;
    bool fahrstrasseAktiv; // Flag, ob eine FahrstraÃŸe aktiviert wurde

    // VollstÃ¤ndige Status-Umsetzung bei Zustandwechsel oder Aktion
    void setFullState(SystemState newState);
};

#endif // STATEMANAGER_H



# Datei: include\SystemState.h

// include/SystemState.h
#ifndef SYSTEMSTATE_H
#define SYSTEMSTATE_H

// Enum fÃ¼r SystemzustÃ¤nde
enum class SystemState {
    STATE_C,        // Schaltung durch Button C
    STATE_D,        // Schaltung durch Button D
    STATE_D1,       // FahrstraÃŸe 1
    STATE_D2,       // FahrstraÃŸe 2
    STATE_D3,       // FahrstraÃŸe 3
    STATE_D4,       // FahrstraÃŸe 4
    STATE_UNKNOWN   // Unbekannter Zustand fÃ¼r Aktionen
};

#endif // SYSTEMSTATE_H



# Datei: include\Utilities.h

// include/Utilities.h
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
#include "SystemState.h"
#include <Arduino.h>

// Struktur zur Verfolgung des Weichenzustands
struct WeicheStatus {
    bool schalten;           // Ob die Weiche geschaltet werden soll
    bool abzweig;            // Richtung der Weiche (true = Abzweig, false = Geradeaus)
    unsigned long startTime; // Startzeit des Schaltimpulses
    bool aktiv;              // Ob die Weiche gerade geschaltet wird
    bool currentDirection;   // Aktuelle Richtung der Weiche: true = Abzweig, false = Geradeaus
};

class Weichensteuerung {
public:
    Weichensteuerung();

    // Muss regelmÃ¤ÃŸig im Hauptloop aufgerufen werden
    void update();

    // Methoden zur FahrstraÃŸe
    void setFahrstrasseD1();
    void setFahrstrasseD2();
    void setFahrstrasseD3();
    void setFahrstrasseD4();

    // Methoden zur Handhabung von Button C und D
    void setStateC();
    void setStateD();

    // Protokolliert die letzten geschalteten Pins
    void getLastSwitchedPins(String& output) const;

private:
    void setWeiche(uint8_t weichenNr, bool abzweig);
    void setFahrstrasse(SystemState fahrstrasse);

    // Neue Methode zur bedingten Weichensetzung
    void setWeicheIfNeeded(uint8_t weichenNr, bool desiredAbzweig);

    // Array zur Verfolgung des Status der Weichen (1 bis 7)
    WeicheStatus weichenStatus[7];

    // Log der letzten geschalteten Pins
    static const int MAX_LOG_SIZE = 10;
    String switchedPinLog[MAX_LOG_SIZE];
    int logIndex;

    void logSwitchedPin(const char* pinName);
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

lib_deps =
    https://github.com/thomasfredericks/Bounce2.git



