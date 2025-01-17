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
    Pin(8, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1↑", "Relais Weiche 1 Abzweig"),
    Pin(9, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1→", "Relais Weiche 1 Geradeaus"),
    Pin(10, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2↑", "Relais Weiche 2 Abzweig"),
    Pin(11, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2→", "Relais Weiche 2 Geradeaus"),
    Pin(12, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3↑", "Relais Weiche 3 Abzweig"),
    Pin(13, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3→", "Relais Weiche 3 Geradeaus"),
    Pin(14, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4↑", "Relais Weiche 4 Abzweig"),
    Pin(15, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4→", "Relais Weiche 4 Geradeaus"),
    Pin(16, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5↑", "Relais Weiche 5 Abzweig"),
    Pin(17, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5→", "Relais Weiche 5 Geradeaus"),
    Pin(18, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6↑", "Relais Weiche 6 Abzweig"),
    Pin(19, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6→", "Relais Weiche 6 Geradeaus"),
    Pin(20, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7↑", "Relais Weiche 7 Abzweig"),
    Pin(21, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7→", "Relais Weiche 7 Geradeaus"),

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
    Pin(12, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D1", "LED Fahrstraße D1"),
    Pin(13, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D2", "LED Fahrstraße D2"),
    Pin(14, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D3", "LED Fahrstraße D3"),
    Pin(15, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D4", "LED Fahrstraße D4")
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
                digitalWrite(currentPin.number, HIGH); // Standardmäßig aus (Active-LOW)
            } else {
                pinMode(currentPin.number, INPUT_PULLUP);
            }
        }
    }
}

// Setup der I/O-Expanders
void PinConfig::setupExpanders() {
    // Initialisiere alle Expander-Register mit 0xFFFF (alle Ausgänge HIGH, LEDs aus, Taster-Pull-ups aktiviert)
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

// Funktion zur Überprüfung, ob ein Button gedrückt ist
bool PinConfig::isButtonPressed(const char* name) {
    const Pin* pin = getPinByName(name);
    if (pin == nullptr) {
        Serial.print(F("Error: Pin "));
        Serial.print(name);
        Serial.println(F(" not found!"));
        return false;
    }

    if (pin->deviceType == DeviceType::RP2040) {
        return digitalRead(pin->number) == LOW;
    } else if (pin->deviceType == DeviceType::EXTENDER) {
        // Lesen von I/O-Expandern
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2);
        if (Wire.available() < 2) {
            Serial.print(F("Error: Could not read from I2C address 0x"));
            Serial.println(pin->extenderAddress, HEX);
            return false;
        }
        uint16_t state = Wire.read() | (Wire.read() << 8);
        return (state & (1 << (pin->number - 1))) == 0; // Bit-Indexierung bei 0
    }

    return false;
}

// Funktion zum Setzen einer LED
void PinConfig::setLED(const char* name, bool state) {
    const Pin* pin = getPinByName(name);
    if (pin == nullptr) {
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
        digitalWrite(pin->number, state ? LOW : HIGH); // Aktiv LOW für LEDs
    } else {
        // LEDs über I/O-Expander steuern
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