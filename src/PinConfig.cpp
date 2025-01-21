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
    Pin(0,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_C",   "Taster Grundzustand"),          // GP0
    Pin(1,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_OP",  "Taster Betriebszustand"),       // GP1
    Pin(2,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D1",  "Taster Fahrstrasse D1"),        // GP2
    Pin(3,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D2",  "Taster Fahrstrasse D2"),        // GP3
    // Pin 4 und Pin 5 entfernt
    Pin(6,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D3",  "Taster Fahrstrasse D3"),        // GP6
    Pin(7,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D4",  "Taster Fahrstrasse D4"),        // GP7

    // ----------------------------
    // RP2040 Relais (Outputs) - 16 Pins
    // ----------------------------
    Pin(8,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL1",  "Relais Fahrspannungsumschaltung"), // GP8
    Pin(9,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL2",  "Relais Richtungsumschaltung"),       // GP9

    // Weichen Relais (Abzweig und Geradeaus für 7 Weichen)
    Pin(10, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1↑", "Relais Weiche 1 Abzweig"),         // GP10
    Pin(11, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1→", "Relais Weiche 1 Geradeaus"),       // GP11
    Pin(12, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2↑", "Relais Weiche 2 Abzweig"),         // GP12
    Pin(13, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2→", "Relais Weiche 2 Geradeaus"),       // GP13
    Pin(14, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3↑", "Relais Weiche 3 Abzweig"),         // GP14
    Pin(15, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3→", "Relais Weiche 3 Geradeaus"),       // GP15
    Pin(16, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4↑", "Relais Weiche 4 Abzweig"),         // GP16
    Pin(17, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4→", "Relais Weiche 4 Geradeaus"),       // GP17
    Pin(18, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5↑", "Relais Weiche 5 Abzweig"),         // GP18
    Pin(19, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5→", "Relais Weiche 5 Geradeaus"),       // GP19
    Pin(20, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6↑", "Relais Weiche 6 Abzweig"),         // GP20
    Pin(21, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6→", "Relais Weiche 6 Geradeaus"),       // GP21
    Pin(22, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7↑", "Relais Weiche 7 Abzweig"),         // GP22
    Pin(23, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7→", "Relais Weiche 7 Geradeaus"),       // GP23

    // ----------------------------
    // RP2040 Status-LEDs (Outputs) - 2 Pins
    // ----------------------------
    Pin(24, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_C", "LED Grundzustand"),              // GP24
    Pin(26, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_D", "LED Betriebszustand"),           // GP25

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
    // Extender 3 (0x22) - LEDs (Outputs, active LOW) - 15 Pins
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

// Initialisierung der Pins
void PinConfig::initializePins() {
    setupPinModes(); // Richten Sie die Pin-Modi gemäß der Konfiguration ein
}

// Initialisierung der I/O-Expanders
void PinConfig::initializeExpanders() {
    setupExpandersInternal(); // Setzen Sie die Expander-Pins auf ihre Standardwerte
}

// Setup aller RP2040-Pins
void PinConfig::setupPinModes() {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) { // Durchlaufen Sie alle definierten Pins
        Pin currentPin = pins[i]; // Aktueller Pin aus dem Array
        if (currentPin.deviceType == DeviceType::RP2040) { // Prüfen, ob der Pin am RP2040 ist
            if (currentPin.isOutput) { // Wenn der Pin ein Ausgang ist
                pinMode(currentPin.number, OUTPUT); // Setzen Sie den Pin als Ausgang
                
                // Unterscheidung nach Gruppe
                if (currentPin.group == PinGroup::SWITCHES) { 
                    // Weichenrelais starten mit LOW (inaktiv)
                    digitalWrite(currentPin.number, LOW); // Setzen Sie den Ausgang auf LOW (ausgeschaltet)
                }
                else if (currentPin.group == PinGroup::STATUS_LEDS) { 
                    // Status-LEDs sind aktiv LOW
                    digitalWrite(currentPin.number, HIGH); // Setzen Sie den Ausgang auf HIGH (LED aus)
                }
                else if (strcmp(currentPin.name, "RL1") == 0 || strcmp(currentPin.name, "RL2") == 0) {
                    // Speziell für RL1 und RL2: Setzen Sie sie standardmäßig auf HIGH (eingeschaltet)
                    digitalWrite(currentPin.number, HIGH); // Setzen Sie den Ausgang auf HIGH (eingeschaltet)
                }
                else { 
                    // Andere Ausgänge (z.B. Relais) bleiben auf LOW (ausgeschaltet)
                    digitalWrite(currentPin.number, LOW); // Setzen Sie den Ausgang auf LOW (ausgeschaltet)
                }
            }
            else { 
                // Eingänge (Taster) bleiben unverändert
                pinMode(currentPin.number, INPUT_PULLUP); // Setzen Sie den Pin als Eingang mit Pull-up-Widerstand
            }
        }
    }
}

// Setup der I/O-Expanders (alle Ausgänge auf HIGH = LEDs aus, Eingänge per Pull-up)
void PinConfig::setupExpandersInternal() {
    uint16_t defaultHigh = 0xFFFF; // Standardmäßig alle Ausgänge auf HIGH setzen

    // Extender 1 (0x20) - Haltepunkt-Taster A
    Wire.beginTransmission(0x20); // Beginnen Sie die Übertragung an Adresse 0x20
    Wire.write(lowByte(defaultHigh)); // Schreiben Sie das niederwertige Byte
    Wire.write(highByte(defaultHigh)); // Schreiben Sie das höherwertige Byte
    Wire.endTransmission(); // Beenden Sie die Übertragung
    delay(5); // Kurze Pause

    // Extender 2 (0x21) - Haltepunkt-Taster B
    Wire.beginTransmission(0x21); // Beginnen Sie die Übertragung an Adresse 0x21
    Wire.write(lowByte(defaultHigh)); // Schreiben Sie das niederwertige Byte
    Wire.write(highByte(defaultHigh)); // Schreiben Sie das höherwertige Byte
    Wire.endTransmission(); // Beenden Sie die Übertragung
    delay(5); // Kurze Pause

    // Extender 3 (0x22) - LEDs
    Wire.beginTransmission(0x22); // Beginnen Sie die Übertragung an Adresse 0x22
    Wire.write(lowByte(defaultHigh)); // Schreiben Sie das niederwertige Byte
    Wire.write(highByte(defaultHigh)); // Schreiben Sie das höherwertige Byte
    Wire.endTransmission(); // Beenden Sie die Übertragung
    delay(5); // Kurze Pause
}

// Prüfen, ob ein Button gedrückt ist (aktiv LOW)
bool PinConfig::isButtonPressed(const char* name) {
    const Pin* pin = getPinByName(name); // Finden Sie den Pin anhand des Namens
    if (!pin) { // Wenn der Pin nicht gefunden wurde
        Serial.print(F("Error: Pin "));
        Serial.print(name);
        Serial.println(F(" nicht gefunden!"));
        return false; // Rückgabe von false bei Fehler
    }

    if (pin->deviceType == DeviceType::RP2040) { // Wenn der Pin am RP2040 ist
        return (digitalRead(pin->number) == LOW); // Prüfen Sie, ob der Pin LOW ist (gedrückt)
    }
    else { 
        // Am Extender
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2); // Fordern Sie 2 Bytes vom Extender an
        if (Wire.available() < 2) { // Wenn weniger als 2 Bytes verfügbar sind
            Serial.print(F("Error: Kann nicht von I2C-Adresse 0x"));
            Serial.print(pin->extenderAddress, HEX);
            Serial.println(F(" lesen."));
            return false; // Rückgabe von false bei Fehler
        }
        uint16_t state = Wire.read() | (Wire.read() << 8); // Lesen Sie den Zustand

        // Aktiv LOW -> Bit = 0 => gedrückt
        return ((state & (1 << (pin->number - 1))) == 0); // Prüfen Sie das entsprechende Bit
    }
}

// LEDs (aktiv LOW) setzen
void PinConfig::setLED(const char* name, bool state) {
    const Pin* pin = getPinByName(name); // Finden Sie den Pin anhand des Namens
    if (!pin) { // Wenn der Pin nicht gefunden wurde
        Serial.print(F("Error: LED "));
        Serial.print(name);
        Serial.println(F(" nicht gefunden!"));
        return; // Beenden Sie die Funktion bei Fehler
    }

    if (!pin->isOutput) { // Wenn der Pin kein Ausgang ist
        Serial.print(F("Error: Pin "));
        Serial.print(name);
        Serial.println(F(" ist kein Ausgang!"));
        return; // Beenden Sie die Funktion bei Fehler
    }

    if (pin->deviceType == DeviceType::RP2040) { // Wenn der Pin am RP2040 ist
        // aktiv LOW => true => digitalWrite LOW (LED an)
        digitalWrite(pin->number, state ? LOW : HIGH); // Setzen Sie den Ausgang entsprechend
    }
    else { 
        // Am Extender
        Wire.requestFrom(pin->extenderAddress, (uint8_t)2); // Fordern Sie 2 Bytes vom Extender an
        uint16_t extState = 0xFFFF; // Standardzustand: alle LEDs aus
        if (Wire.available() >= 2) { // Wenn genügend Daten verfügbar sind
            extState = Wire.read() | (Wire.read() << 8); // Lesen Sie den aktuellen Zustand
        }
        if (state) { // Wenn die LED eingeschaltet werden soll
            extState &= ~(1 << (pin->number - 1)); // Setzen Sie das entsprechende Bit auf 0 (LOW)
        }
        else { // Wenn die LED ausgeschaltet werden soll
            extState |= (1 << (pin->number - 1)); // Setzen Sie das entsprechende Bit auf 1 (HIGH)
        }
        Wire.beginTransmission(pin->extenderAddress); // Beginnen Sie die Übertragung an die Extender-Adresse
        Wire.write(lowByte(extState)); // Schreiben Sie das niederwertige Byte
        Wire.write(highByte(extState)); // Schreiben Sie das höherwertige Byte
        Wire.endTransmission(); // Beenden Sie die Übertragung
        delay(2); // Kleine Pause zur Sicherstellung der Schreibvorgänge
    }
}

// Hilfsfunktion: Pin nach Name suchen
const Pin* PinConfig::getPinByName(const char* name) {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) { // Durchlaufen Sie alle Pins
        if (strcmp(pins[i].name, name) == 0) { // Vergleichen Sie den Namen
            return &pins[i]; // Rückgabe des gefundenen Pins
        }
    }
    return nullptr; // Rückgabe von nullptr, wenn nicht gefunden
}

// Methode zum Abrufen der Pin-Instanz anhand der Pin-Nummer (nur RP2040)
const Pin* PinConfig::getPinByNumber(uint8_t devicePinNumber) {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) { // Durchlaufen Sie alle Pins
        if (pins[i].deviceType == DeviceType::RP2040 && pins[i].number == devicePinNumber) { // Prüfen Sie Gerätetyp und Pin-Nummer
            return &pins[i]; // Rückgabe des gefundenen Pins
        }
    }
    return nullptr; // Rückgabe von nullptr, wenn nicht gefunden
}

// Neue Methode zur Überprüfung des I2C-Status
String PinConfig::getI2CStatus() {
    String status = "I2C Status: "; // Initialisieren des Status-Strings
    uint8_t extenderAdressen[] = {0x20, 0x21, 0x22}; // Adressen der I/O-Expander
    const int numExpanders = sizeof(extenderAdressen) / sizeof(extenderAdressen[0]); // Anzahl der Expander

    for(int i = 0; i < numExpanders; i++) { // Durchlaufen Sie alle Expander-Adressen
        uint8_t addr = extenderAdressen[i]; // Aktuelle Extender-Adresse
        Wire.beginTransmission(addr); // Beginnen Sie die Übertragung an die Extender-Adresse
        if(Wire.endTransmission() == 0) { // Wenn die Übertragung erfolgreich war
            status += "0x" + String(addr, HEX) + ": OK, "; // Fügen Sie den Status hinzu
        }
        else { // Wenn die Übertragung fehlgeschlagen ist
            status += "0x" + String(addr, HEX) + ": ERROR, "; // Fügen Sie den Fehlerstatus hinzu
        }
    }

    // Entfernen des letzten Kommas und Leerzeichens
    if(status.endsWith(", ")) {
        status.remove(status.length()-2); // Entfernen Sie die letzten zwei Zeichen
    }

    return status; // Rückgabe des Status-Strings
}
