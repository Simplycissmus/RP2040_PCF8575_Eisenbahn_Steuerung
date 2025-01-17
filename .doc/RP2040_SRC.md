# Datei: src\Haltepunktsteuerung.cpp

// src/Haltepunktsteuerung.cpp
#include "Haltepunktsteuerung.h"
#include "StateManager.h"
#include <Arduino.h>
#include <Wire.h>

// Definition der Haltepunkt-ZustÃ¤nde fÃ¼r C und D
// Index 0 = C-Zustand, Index 1 = D-Zustand
const bool Haltepunktsteuerung::haltepunkteZustaende[2][ANZAHL_HALTEPUNKTE] = {
    // C-Zustand (Grundzustand)
    {true,  false, false, false, false, true,  true,  false, false, false, true},
    // D-Zustand (Betriebszustand)
    {false, true,  false, false, false, true,  false, false, false, false, true}
};

Haltepunktsteuerung::Haltepunktsteuerung() {
    // Alle Haltepunkte initial ausschalten
    for (uint8_t i = 0; i < ANZAHL_HALTEPUNKTE; i++) {
        haltepunktStatus[i] = false;
    }
}

void Haltepunktsteuerung::setHaltepunkte(SystemState state) {
    // Zustandsindex bestimmen (0 = C, 1 = D)
    uint8_t stateIndex = (state == SystemState::STATE_C) ? 0 : 1;
    
    // Alle Haltepunkte gemÃ¤ÃŸ Matrix setzen
    for (uint8_t i = 0; i < ANZAHL_HALTEPUNKTE; i++) {
        setHaltepunktGruen(i + 1, haltepunkteZustaende[stateIndex][i]);
    }
}

void Haltepunktsteuerung::processHaltepunkte() {
    // Extender 1 (0x20) -> GrÃ¼ne Taster (T_1A - T_11A)
    uint16_t ext1_state = readExtender(0x20);
    // Extender 2 (0x21) -> Rote Taster (T_1B - T_11B)
    uint16_t ext2_state = readExtender(0x21);

    // Verarbeitung der Tastereingaben
    for (uint8_t i = 0; i < ANZAHL_HALTEPUNKTE; i++) {
        uint8_t nummer = i + 1;
        
        // GrÃ¼ner Taster gedrÃ¼ckt? (Active LOW)
        if (!(ext1_state & (1 << i))) {
            setHaltepunktGruen(nummer, true);
        }
        
        // Roter Taster gedrÃ¼ckt? (Active LOW)
        if (!(ext2_state & (1 << i))) {
            setHaltepunktGruen(nummer, false);
        }
    }
}

bool Haltepunktsteuerung::isHaltepunktGruen(uint8_t nummer) const {
    if (!validateHaltepunkt(nummer)) return false;
    return haltepunktStatus[nummer - 1];
}

void Haltepunktsteuerung::setHaltepunktGruen(uint8_t nummer, bool aktiv) {
    if (!validateHaltepunkt(nummer)) return;
    
    // Nur Ã¤ndern wenn nÃ¶tig
    if (haltepunktStatus[nummer - 1] != aktiv) {
        if (setHaltepunktLED(nummer, aktiv)) {
            haltepunktStatus[nummer - 1] = aktiv;
        }
    }
}

bool Haltepunktsteuerung::setHaltepunktLED(uint8_t nummer, bool aktiv) {
    if (!validateHaltepunkt(nummer)) return false;

    // Extender 3 (0x22) steuert die grÃ¼nen LEDs
    uint16_t state = readExtender(0x22);
    
    if (aktiv) {
        state &= ~(1 << (nummer - 1));  // Bit auf 0 setzen (LED an)
    } else {
        state |= (1 << (nummer - 1));   // Bit auf 1 setzen (LED aus)
    }
    
    return writeExtender(0x22, state);
}

uint16_t Haltepunktsteuerung::readExtender(uint8_t addr) const {
    waitForI2C();
    
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() != 0) {
        handleError("I2C Lesefehler");
        return 0xFFFF;  // Alle Bits HIGH im Fehlerfall
    }

    Wire.requestFrom(addr, (uint8_t)2);
    if (Wire.available() >= 2) {
        uint8_t lowByte = Wire.read();
        uint8_t highByte = Wire.read();
        return (highByte << 8) | lowByte;
    }
    
    handleError("I2C unvollstÃ¤ndige Daten");
    return 0xFFFF;
}

bool Haltepunktsteuerung::writeExtender(uint8_t addr, uint16_t data) const {
    waitForI2C();
    
    Wire.beginTransmission(addr);
    Wire.write(lowByte(data));
    Wire.write(highByte(data));
    
    if (Wire.endTransmission() != 0) {
        handleError("I2C Schreibfehler");
        return false;
    }
    return true;
}

bool Haltepunktsteuerung::validateHaltepunkt(uint8_t nummer) const {
    if (nummer < 1 || nummer > ANZAHL_HALTEPUNKTE) {
        handleError("UngÃ¼ltige Haltepunktnummer");
        return false;
    }
    return true;
}

void Haltepunktsteuerung::printHaltepunktStatus() const {
    Serial.println(F("Haltepunkt Status:"));
    for (uint8_t i = 0; i < ANZAHL_HALTEPUNKTE; i++) {
        Serial.print(F("Haltepunkt "));
        Serial.print(i + 1);
        Serial.print(F(": "));
        Serial.println(haltepunktStatus[i] ? F("GRÃœN") : F("ROT"));
    }
}

bool Haltepunktsteuerung::checkI2CResponse(uint8_t address) const {
    Wire.beginTransmission(address);
    return (Wire.endTransmission() == 0);
}

void Haltepunktsteuerung::waitForI2C() const {
    const unsigned long timeout = 100; // 100ms Timeout
    unsigned long startTime = millis();
    
    while (Wire.busy()) {
        if (millis() - startTime > timeout) {
            handleError("I2C Timeout");
            break;
        }
        delay(1);
    }
}

void Haltepunktsteuerung::handleError(const char* message) const {
    Serial.print(F("ERROR Haltepunktsteuerung: "));
    Serial.println(message);
}



# Datei: src\main.cpp

// src/main.cpp
#include <Arduino.h>
#include <Wire.h>
#include "PinConfig.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"

// Instanzen 
StateManager stateManager;
Weichensteuerung weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;

// Timer fÃ¼r Debug-Ausgabe
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000; // 1 Sekunde

// Timer fÃ¼r Heartbeat LED
unsigned long lastHeartbeatTime = 0;
const unsigned long heartbeatInterval = 500; // 0.5 Sekunden
bool heartbeatState = false;

// Liste aller LED-Namen zur Startsequenz
const char* ledNames[] = {
    "L_C", "L_D",
    "L_1A", "L_2A", "L_3A", "L_4A", "L_5A",
    "L_6A", "L_7A", "L_8A", "L_9A", "L_10A",
    "L_11A", "L_D1", "L_D2", "L_D3", "L_D4"
};
const int totalLEDs = sizeof(ledNames) / sizeof(ledNames[0]);

// Startsequenz 
void startSequence() {
    Serial.println(F("Starte Startsequenz..."));
    
    // Alle LEDs erstmal aus
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], false);
    }
    
    // Nacheinander kurz einschalten
    for (int i = 0; i < totalLEDs; i++) {
        PinConfig::setLED(ledNames[i], true);
        delay(100);
        PinConfig::setLED(ledNames[i], false);
        delay(50);
    }

    // Alle LEDs blinken zweimal zur BestÃ¤tigung
    for (int blink = 0; blink < 2; blink++) {
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], true);
        }
        delay(200);
        for (int i = 0; i < totalLEDs; i++) {
            PinConfig::setLED(ledNames[i], false);
        }
        delay(200);
    }
    Serial.println(F("Startsequenz abgeschlossen."));
}

// VollstÃ¤ndige Status-Umsetzung bei Zustandwechsel
void setFullState(SystemState newState) {
    // 1. Alle AusgÃ¤nge definiert ausschalten
    // LEDs
    PinConfig::setLED("L_C", false);
    PinConfig::setLED("L_D", false);
    PinConfig::setLED("L_D1", false);
    PinConfig::setLED("L_D2", false);
    PinConfig::setLED("L_D3", false);
    PinConfig::setLED("L_D4", false);
    
    // Hauptrelais 
    digitalWrite(PinConfig::getPinNumber("RL1"), HIGH); // Relais aus
    digitalWrite(PinConfig::getPinNumber("RL2"), HIGH); // Relais aus

    // 2. Neuen Zustand vollstÃ¤ndig aufbauen
    switch (newState) {
        case SystemState::STATE_C:
            PinConfig::setLED("L_C", true);
            weichensteuerung.setWeichenzustandC();
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_C);
            break;

        case SystemState::STATE_D:
            PinConfig::setLED("L_D", true);
            digitalWrite(PinConfig::getPinNumber("RL1"), LOW); // Relais an
            digitalWrite(PinConfig::getPinNumber("RL2"), LOW); // Relais an
            weichensteuerung.setWeichenzustandD();
            haltepunktsteuerung.setHaltepunkte(SystemState::STATE_D);
            break;

        case SystemState::STATE_D1:
            PinConfig::setLED("L_D1", true);
            digitalWrite(PinConfig::getPinNumber("RL1"), LOW); // Relais an
            weichensteuerung.setFahrstrasseD1();
            break;

        case SystemState::STATE_D2:
            PinConfig::setLED("L_D2", true);
            digitalWrite(PinConfig::getPinNumber("RL1"), LOW); // Relais an
            weichensteuerung.setFahrstrasseD2();
            break;

        case SystemState::STATE_D3:
            PinConfig::setLED("L_D3", true);
            digitalWrite(PinConfig::getPinNumber("RL1"), LOW); // Relais an
            weichensteuerung.setFahrstrasseD3();
            break;

        case SystemState::STATE_D4:
            PinConfig::setLED("L_D4", true);
            digitalWrite(PinConfig::getPinNumber("RL1"), LOW); // Relais an
            weichensteuerung.setFahrstrasseD4();
            break;

        default:
            break;
    }
}

// Liest Taster und bestimmt den neuen Zustand
SystemState handleInputs() {
    // Debounce Zeit
    static unsigned long lastDebounceTime = 0;
    const unsigned long debounceDelay = 50;

    // Aktuelle Zeit
    unsigned long currentTime = millis();

    // Nur alle 50ms prÃ¼fen
    if (currentTime - lastDebounceTime < debounceDelay) {
        return stateManager.getCurrentState();
    }

    // Taster prÃ¼fen mit PrioritÃ¤t
    if (PinConfig::isButtonPressed("T_C")) {
        lastDebounceTime = currentTime;
        return SystemState::STATE_C;
    }
    if (PinConfig::isButtonPressed("T_D")) {
        lastDebounceTime = currentTime;
        return SystemState::STATE_D;
    }
    if (PinConfig::isButtonPressed("T_D1")) {
        lastDebounceTime = currentTime;
        return SystemState::STATE_D1;
    }
    if (PinConfig::isButtonPressed("T_D2")) {
        lastDebounceTime = currentTime;
        return SystemState::STATE_D2;
    }
    if (PinConfig::isButtonPressed("T_D3")) {
        lastDebounceTime = currentTime;
        return SystemState::STATE_D3;
    }
    if (PinConfig::isButtonPressed("T_D4")) {
        lastDebounceTime = currentTime;
        return SystemState::STATE_D4;
    }

    // Keine Ã„nderung
    return stateManager.getCurrentState();
}

void setup() {
    Serial.begin(115200);
    while (!Serial) delay(10);
    Serial.println(F("Eisenbahnsteuerung Start"));

    // Pins (RP2040) initialisieren
    PinConfig::initializePins();
    
    // I2C starten
    Wire.begin();
    Wire.setClock(100000); // 100 kHz fÃ¼r StabilitÃ¤t
    
    // I2C Extender initialisieren
    if (!PinConfig::initializeExpanders()) {
        Serial.println(F("FEHLER: I2C Extender nicht gefunden!"));
        while(1) {
            digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
            delay(100); // Schnelles Blinken = Fehler
        }
    }

    // Startsequenz durchfÃ¼hren
    startSequence();

    // Starte im Grundzustand C
    stateManager.setState(SystemState::STATE_C);
    setFullState(SystemState::STATE_C);

    Serial.println(F("System bereit"));
}

void loop() {
    // 1) Heartbeat
    unsigned long currentMillis = millis();
    if (currentMillis - lastHeartbeatTime >= heartbeatInterval) {
        lastHeartbeatTime = currentMillis;
        heartbeatState = !heartbeatState;
        digitalWrite(LED_BUILTIN, heartbeatState);
    }

    // 2) Zustandswechsel prÃ¼fen
    SystemState newState = handleInputs();
    if (newState != stateManager.getCurrentState()) {
        stateManager.setState(newState);
        setFullState(newState);
        delay(10); // Kurze Pause
    }

    // 3) Haltepunkte verarbeiten 
    haltepunktsteuerung.processHaltepunkte();

    // 4) Weichen updaten (Impulsdauer)
    weichensteuerung.update();

    // 5) Debug Ausgaben
    if (currentMillis - lastDebugTime >= debugInterval) {
        lastDebugTime = currentMillis;
        
        // I2C Status
        Wire.beginTransmission(0x20);
        uint8_t error = Wire.endTransmission();
        
        Serial.print(F("Status: "));
        Serial.print(stateManager.getStateName());
        Serial.print(F(" | I2C: "));
        Serial.print(error == 0 ? "OK" : "ERR");
        Serial.println();
    }

    delay(5); // Grundlegende Loop-VerzÃ¶gerung
}



# Datei: src\PinConfig.cpp

// src/PinConfig.cpp
#include "PinConfig.h"
#include <Arduino.h>
#include <Wire.h>

// Statische Variablen initialisieren
uint16_t PinConfig::extenderState[3] = {0xFFFF, 0xFFFF, 0xFFFF};
uint32_t PinConfig::lastExtenderRead[3] = {0, 0, 0};

// Pin-Definition
Pin PinConfig::pins[PinConfig::TOTAL_PINS] = {
    // RP2040 Taster (Inputs, Pull-up)
    Pin(0,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_C",  "Taster Grundzustand"),
    Pin(1,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D",  "Taster Betriebszustand"),
    Pin(2,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D1", "Taster Fahrstrasse D1"),
    Pin(3,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D2", "Taster Fahrstrasse D2"),
    Pin(6,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D3", "Taster Fahrstrasse D3"),
    Pin(7,  DeviceType::RP2040, 0x00, PinGroup::OPERATING_MODE, false, "T_D4", "Taster Fahrstrasse D4"),

    // RP2040 Hauptrelais (Outputs, active LOW)
    Pin(8,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL1", "Relais Fahrspannungsumschaltung"),
    Pin(9,  DeviceType::RP2040, 0x00, PinGroup::MAIN_CONTROL, true, "RL2", "Relais Richtungsumschaltung"),

    // RP2040 Weichenrelais (Outputs, Impuls LOW)
    Pin(10, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1â†‘", "Relais Weiche 1 Abzweig"),
    Pin(11, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W1â†’", "Relais Weiche 1 Geradeaus"),
    Pin(12, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2â†‘", "Relais Weiche 2 Abzweig"),
    Pin(13, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W2â†’", "Relais Weiche 2 Geradeaus"),
    Pin(14, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3â†‘", "Relais Weiche 3 Abzweig"),
    Pin(15, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W3â†’", "Relais Weiche 3 Geradeaus"),
    Pin(16, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4â†‘", "Relais Weiche 4 Abzweig"),
    Pin(17, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W4â†’", "Relais Weiche 4 Geradeaus"),
    Pin(18, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5â†‘", "Relais Weiche 5 Abzweig"),
    Pin(19, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W5â†’", "Relais Weiche 5 Geradeaus"),
    Pin(20, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6â†‘", "Relais Weiche 6 Abzweig"),
    Pin(21, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W6â†’", "Relais Weiche 6 Geradeaus"),
    Pin(22, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7â†‘", "Relais Weiche 7 Abzweig"),
    Pin(23, DeviceType::RP2040, 0x00, PinGroup::SWITCHES, true, "R_W7â†’", "Relais Weiche 7 Geradeaus"),

    // RP2040 Status-LEDs (Outputs, active LOW)
    Pin(24, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_C", "LED Grundzustand"),
    Pin(25, DeviceType::RP2040, 0x00, PinGroup::STATUS_LEDS, true, "L_D", "LED Betriebszustand"),

    // Extender 1 (0x20) - Haltepunkt-Taster A (Inputs)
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

    // Extender 2 (0x21) - Haltepunkt-Taster B (Inputs)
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

    // Extender 3 (0x22) - LEDs (Outputs, active LOW)
    Pin(1,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_1A",  "LED Haltepunkt 1A"),
    Pin(2,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_2A",  "LED Haltepunkt 2A"),
    Pin(3,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_3A",  "LED Haltepunkt 3A"),
    Pin(4,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_4A",  "LED Haltepunkt 4A"),
    Pin(5,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_5A",  "LED Haltepunkt 5A"),
    Pin(6,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_6A",  "LED Haltepunkt 6A"),
    Pin(7,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_7A",  "LED Haltepunkt 7A"),
    Pin(8,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_8A",  "LED Haltepunkt 8A"),
    Pin(9,  DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_9A",  "LED Haltepunkt 9A"),
    Pin(10, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_10A", "LED Haltepunkt 10A"),
    Pin(11, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_11A", "LED Haltepunkt 11A"),
    Pin(12, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D1",  "LED Fahrstrasse D1"),
    Pin(13, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D2",  "LED Fahrstrasse D2"),
    Pin(14, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D3",  "LED Fahrstrasse D3"),
    Pin(15, DeviceType::EXTENDER, 0x22, PinGroup::STATUS_LEDS, true, "L_D4",  "LED Fahrstrasse D4")
};

bool PinConfig::initializePins() {
    return setupPinModes();
}

bool PinConfig::initializeExpanders() {
    return setupExtenders();
}

bool PinConfig::setupPinModes() {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        if (pins[i].deviceType == DeviceType::RP2040) {
            if (pins[i].isOutput) {
                pinMode(pins[i].number, OUTPUT);
                digitalWrite(pins[i].number, HIGH); // Active LOW, initial aus
            } else {
                pinMode(pins[i].number, INPUT_PULLUP);
            }
        }
    }
    return true;
}

bool PinConfig::setupExtenders() {
    // Standardkonfiguration: Alle Pins auf HIGH
    uint16_t defaultState = 0xFFFF;
    
    // Extender 1 & 2 als Input konfigurieren
    if (!writeExtender(EXTENDER1_ADDR, defaultState)) return false;
    if (!writeExtender(EXTENDER2_ADDR, defaultState)) return false;
    
    // Extender 3 als Output konfigurieren
    if (!writeExtender(EXTENDER3_ADDR, defaultState)) return false;
    
    return true;
}

bool PinConfig::isButtonPressed(const char* name) {
    const Pin* pin = getPinByName(name);
    if (!pin || pin->isOutput) return false;

    if (pin->deviceType == DeviceType::RP2040) {
        return (digitalRead(pin->number) == LOW);
    } else {
        uint16_t state = readExtender(pin->extenderAddress);
        return !(state & (1 << (pin->number - 1)));
    }
}

void PinConfig::setLED(const char* name, bool state) {
    const Pin* pin = getPinByName(name);
    if (!pin || !pin->isOutput) return;

    if (pin->deviceType == DeviceType::RP2040) {
        digitalWrite(pin->number, state ? LOW : HIGH); // Active LOW
    } else {
        uint16_t currentState = readExtender(pin->extenderAddress);
        if (state) {
            currentState &= ~(1 << (pin->number - 1)); // Bit auf 0 = LED an
        } else {
            currentState |= (1 << (pin->number - 1));  // Bit auf 1 = LED aus
        }
        writeExtender(pin->extenderAddress, currentState);
    }
}

uint8_t PinConfig::getPinNumber(const char* name) {
    const Pin* pin = getPinBy



uint8_t PinConfig::getPinNumber(const char* name) {
const Pin* pin = getPinByName(name);
if (!pin) {
    Serial.print(F("ERROR: Pin nicht gefunden: "));
    Serial.println(name);
    return 255; // UngÃ¼ltige Pin-Nummer
}
return pin->number;

}

uint16_t PinConfig::readExtender(uint8_t address) {
    // Cache Ã¼berprÃ¼fen
    uint8_t index = address - EXTENDER1_ADDR;
    uint32_t now = millis();
    if (now - lastExtenderRead[index] < EXTENDER_READ_INTERVAL) {
        return extenderState[index];
    }

    // Neuen Wert lesen
    Wire.beginTransmission(address);
    if (Wire.endTransmission() != 0) {
        return 0xFFFF; // Fehlerfall: Alle Bits HIGH
    }

    Wire.requestFrom(address, (uint8_t)2);
    if (Wire.available() >= 2) {
        uint8_t lowByte = Wire.read();
        uint8_t highByte = Wire.read();
        extenderState[index] = (highByte << 8) | lowByte;
        lastExtenderRead[index] = now;
        return extenderState[index];
    }

    return 0xFFFF; // Fehlerfall: Alle Bits HIGH
}

bool PinConfig::writeExtender(uint8_t address, uint16_t data) {
    Wire.beginTransmission(address);
    Wire.write(lowByte(data));
    Wire.write(highByte(data));
    return (Wire.endTransmission() == 0);
}

const Pin* PinConfig::getPinByName(const char* name) {
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        if (strcmp(pins[i].name, name) == 0) {
            return &pins[i];
        }
    }
    return nullptr;
}

bool PinConfig::validatePin(const Pin* pin) {
    if (!pin) return false;
    
    if (pin->deviceType == DeviceType::RP2040) {
        return pin->number < 30; // Max GPIO Pins des RP2040
    } else {
        return pin->number < 16 && isValidExtenderAddress(pin->extenderAddress);
    }
}

bool PinConfig::waitForI2C() {
    unsigned long startTime = millis();
    while (Wire.busy()) {
        if (millis() - startTime > 100) { // 100ms Timeout
            return false;
        }
        delay(1);
    }
    return true;
}

bool PinConfig::checkI2CResponse(uint8_t address) {
    Wire.beginTransmission(address);
    return (Wire.endTransmission() == 0);
}

void PinConfig::handleError(const char* message) {
    Serial.print(F("ERROR: "));
    Serial.println(message);
    // Hier kÃ¶nnte zusÃ¤tzliche Fehlerbehandlung erfolgen
}

void PinConfig::printPinStatus() {
    Serial.println(F("Pin Status:"));
    for (uint8_t i = 0; i < TOTAL_PINS; i++) {
        const Pin& pin = pins[i];
        Serial.print(pin.name);
        Serial.print(F(": "));
        
        if (pin.deviceType == DeviceType::RP2040) {
            if (pin.isOutput) {
                Serial.println(digitalRead(pin.number) == LOW ? "AN" : "AUS");
            } else {
                Serial.println(digitalRead(pin.number) == LOW ? "GEDRÃœCKT" : "NICHT GEDRÃœCKT");
            }
        } else {
            uint16_t state = readExtender(pin.extenderAddress);
            bool pinState = state & (1 << (pin.number - 1));
            if (pin.isOutput) {
                Serial.println(pinState ? "AUS" : "AN");
            } else {
                Serial.println(pinState ? "NICHT GEDRÃœCKT" : "GEDRÃœCKT");
            }
        }
    }
}

const char* PinConfig::getPinDescription(const char* name) {
    const Pin* pin = getPinByName(name);
    return pin ? pin->description : "Unbekannter Pin";
}



# Datei: src\StateManager.cpp

// src/StateManager.cpp
#include "StateManager.h"
#include "PinConfig.h"
#include <Arduino.h>

StateManager::StateManager() : currentState(SystemState::STATE_C), lastStateChange(0) {
    // Startzustand ist C (Grundzustand)
}

SystemState StateManager::getCurrentState() const {
    return currentState;
}

void StateManager::setState(SystemState newState) {
    // UngÃ¼ltige ZustandsÃ¼bergÃ¤nge verhindern
    if (!isValidStateTransition(currentState, newState)) {
        Serial.print(F("UngÃ¼ltiger ZustandsÃ¼bergang von "));
        Serial.print(getStateName());
        Serial.print(F(" nach "));
        Serial.println(getStateName());
        return;
    }

    SystemState oldState = currentState;
    currentState = newState;
    lastStateChange = millis();
    
    // Zustandswechsel loggen
    logStateTransition(oldState, newState);
    
    // Event Handler aufrufen
    onStateChange(oldState, newState);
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

bool StateManager::isOperatingState() const {
    return currentState != SystemState::STATE_C;
}

bool StateManager::isDrivingRoute() const {
    return currentState == SystemState::STATE_D1 ||
           currentState == SystemState::STATE_D2 ||
           currentState == SystemState::STATE_D3 ||
           currentState == SystemState::STATE_D4;
}

void StateManager::onStateChange(SystemState oldState, SystemState newState) {
    // Mindestzeit zwischen Zustandswechseln
    const unsigned long MIN_STATE_TIME = 100; // 100ms
    
    // PrÃ¼fen ob genug Zeit seit letztem Wechsel vergangen
    unsigned long now = millis();
    if (now - lastStateChange < MIN_STATE_TIME) {
        delay(MIN_STATE_TIME - (now - lastStateChange));
    }

    // Debug Ausgabe
    Serial.print(F("Zustandswechsel von "));
    Serial.print(oldState == SystemState::STATE_C ? "C" : 
                oldState == SystemState::STATE_D ? "D" : 
                oldState == SystemState::STATE_D1 ? "D1" :
                oldState == SystemState::STATE_D2 ? "D2" :
                oldState == SystemState::STATE_D3 ? "D3" :
                oldState == SystemState::STATE_D4 ? "D4" : "?");
    Serial.print(F(" nach "));
    Serial.println(newState == SystemState::STATE_C ? "C" :
                  newState == SystemState::STATE_D ? "D" :
                  newState == SystemState::STATE_D1 ? "D1" :
                  newState == SystemState::STATE_D2 ? "D2" :
                  newState == SystemState::STATE_D3 ? "D3" :
                  newState == SystemState::STATE_D4 ? "D4" : "?");
}

bool StateManager::isValidStateTransition(SystemState oldState, SystemState newState) const {
    // C ist immer ein erlaubter Zielzustand
    if (newState == SystemState::STATE_C) {
        return true;
    }

    // Von C aus sind alle ZustÃ¤nde erlaubt
    if (oldState == SystemState::STATE_C) {
        return true;
    }

    // Von D aus sind nur Fahrstrassen oder C erlaubt
    if (oldState == SystemState::STATE_D) {
        return newState == SystemState::STATE_C ||
               newState == SystemState::STATE_D1 ||
               newState == SystemState::STATE_D2 ||
               newState == SystemState::STATE_D3 ||
               newState == SystemState::STATE_D4;
    }

    // Von einer Fahrstrasse aus ist nur C erlaubt
    if (isDrivingRoute()) {
        return newState == SystemState::STATE_C;
    }

    // Alle anderen ÃœbergÃ¤nge verbieten
    return false;
}

void StateManager::logStateTransition(SystemState oldState, SystemState newState) const {
    unsigned long now = millis();
    Serial.print(now);
    Serial.print(F(" ms: "));
    Serial.print(F("Zustand "));
    Serial.print(getStateName());
    Serial.print(F(" -> "));
    
    switch(newState) {
        case SystemState::STATE_C:
            Serial.println(F("C (Grundzustand)"));
            break;
        case SystemState::STATE_D:
            Serial.println(F("D (Betriebszustand)"));
            break;
        case SystemState::STATE_D1:
            Serial.println(F("D1 (Fahrstrasse 1)"));
            break;
        case SystemState::STATE_D2:
            Serial.println(F("D2 (Fahrstrasse 2)"));
            break;
        case SystemState::STATE_D3:
            Serial.println(F("D3 (Fahrstrasse 3)"));
            break;
        case SystemState::STATE_D4:
            Serial.println(F("D4 (Fahrstrasse 4)"));
            break;
        default:
            Serial.println(F("Unbekannt"));
            break;
    }
}



# Datei: src\Utilities.cpp

// src/Utilities.cpp
#include "Utilities.h"
#include <Wire.h>

bool Utilities::debounceButton(bool currentState, bool& lastState, unsigned long& lastDebounceTime) {
    bool changed = false;
    
    // Wenn sich der Zustand geÃ¤ndert hat
    if (currentState != lastState) {
        lastDebounceTime = millis();
    }
    
    // Wenn genug Zeit seit der letzten Ã„nderung vergangen ist
    if ((millis() - lastDebounceTime) > Debounce::DELAY) {
        if (currentState != lastState) {
            lastState = currentState;
            changed = true;
        }
    }
    
    return changed;
}

bool Utilities::checkTimeout(unsigned long startTime, unsigned long timeout) {
    return (millis() - startTime) > timeout;
}

bool Utilities::waitForI2C() {
    unsigned long startTime = millis();
    while (Wire.busy()) {
        if (checkTimeout(startTime, I2C::TIMEOUT)) {
            Serial.println(F("ERROR: I2C Timeout"));
            return false;
        }
        delay(1);
    }
    return true;
}

bool Utilities::checkI2CResponse(uint8_t address) {
    Wire.beginTransmission(address);
    uint8_t error = Wire.endTransmission();
    
    if (error != 0) {
        Serial.print(F("I2C Error "));
        Serial.print(error);
        Serial.print(F(" at address 0x"));
        printHex(address);
        Serial.println();
        return false;
    }
    return true;
}

void Utilities::toggleLED(uint8_t pin) {
    digitalWrite(pin, !digitalRead(pin));
}

void Utilities::blinkLED(uint8_t pin, uint8_t times, unsigned long duration) {
    for (uint8_t i = 0; i < times; i++) {
        digitalWrite(pin, HIGH);
        delay(duration / 2);
        digitalWrite(pin, LOW);
        delay(duration / 2);
    }
}

void Utilities::printTimestamp() {
    unsigned long time = millis();
    
    // Formatiere Zeit als [MM:SS.mmm]
    unsigned long minutes = time / 60000;
    unsigned long seconds = (time % 60000) / 1000;
    unsigned long millis = time % 1000;
    
    Serial.print(F("["));
    if (minutes < 10) Serial.print(F("0"));
    Serial.print(minutes);
    Serial.print(F(":"));
    if (seconds < 10) Serial.print(F("0"));
    Serial.print(seconds);
    Serial.print(F("."));
    if (millis < 100) Serial.print(F("0"));
    if (millis < 10) Serial.print(F("0"));
    Serial.print(millis);
    Serial.print(F("] "));
}

void Utilities::printHex(uint8_t value) {
    if (value < 0x10) Serial.print(F("0"));
    Serial.print(value, HEX);
}

void Utilities::printBinary(uint16_t value) {
    for (int8_t i = 15; i >= 0; i--) {
        Serial.print(bitRead(value, i));
        if (i % 4 == 0) Serial.print(' ');
    }
}



# Datei: src\Weichensteuerung.cpp

// src/Weichensteuerung.cpp
#include "Weichensteuerung.h"
#include "StateManager.h"
#include <Arduino.h>

Weichensteuerung::Weichensteuerung() {
    // Weichen-Status initialisieren
    for (int i = 0; i < ANZAHL_WEICHEN; i++) {
        weichenStatus[i] = WeicheStatus();
    }
}

void Weichensteuerung::update() {
    updateWeichenImpulse();
}

void Weichensteuerung::setWeichenzustandC() {
    // Grundzustand gemÃ¤ÃŸ Matrix
    setWeiche(1, false);  // W1â†’ gerade
    setWeiche(2, false);  // W2â†’ gerade
    setWeiche(3, false);  // W3â†’ gerade
    setWeiche(4, false);  // W4â†’ gerade
    setWeiche(5, false);  // W5â†’ gerade
    setWeiche(6, true);   // W6â†‘ abzweig
    setWeiche(7, false);  // W7â†’ gerade
}

void Weichensteuerung::setWeichenzustandD() {
    // Betriebszustand gemÃ¤ÃŸ Matrix
    setWeiche(1, true);   // W1â†‘ abzweig
    setWeiche(2, false);  // W2â†’ gerade
    setWeiche(3, false);  // W3â†’ gerade
    setWeiche(4, true);   // W4â†‘ abzweig
    setWeiche(5, false);  // W5â†’ gerade
    setWeiche(6, true);   // W6â†‘ abzweig
    setWeiche(7, false);  // W7â†’ gerade
}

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

bool Weichensteuerung::isWeicheAktiv(uint8_t weichenNr) const {
    if (!validateWeichenNr(weichenNr)) return false;
    return weichenStatus[weichenNr-1].aktiv;
}

bool Weichensteuerung::isWeicheAbzweig(uint8_t weichenNr) const {
    if (!validateWeichenNr(weichenNr)) return false;
    return weichenStatus[weichenNr-1].abzweig;
}

bool Weichensteuerung::isAnyWeicheAktiv() const {
    for (int i = 0; i < ANZAHL_WEICHEN; i++) {
        if (weichenStatus[i].aktiv) return true;
    }
    return false;
}

void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (!validateWeichenNr(weichenNr)) {
        handleError("UngÃ¼ltige Weichennummer");
        return;
    }

    // Index im Array ist 0-basiert
    int index = weichenNr - 1;
    
    // Wenn Weiche bereits aktiv oder im gewÃ¼nschten Zustand, nichts tun
    if (weichenStatus[index].aktiv || 
        (weichenStatus[index].abzweig == abzweig && !weichenStatus[index].schalten)) {
        return;
    }

    // Weichenstatus setzen
    weichenStatus[index].schalten = true;
    weichenStatus[index].abzweig = abzweig;
    weichenStatus[index].startTime = millis();
    weichenStatus[index].aktiv = true;

    // Relais schalten (active LOW)
    uint8_t pin = getWeichenPin(weichenNr, abzweig);
    digitalWrite(pin, LOW);

    // Debug
    Serial.print(F("Weiche "));
    Serial.print(weichenNr);
    Serial.print(F(" geschaltet auf "));
    Serial.println(abzweig ? F("Abzweig (LOW)") : F("Geradeaus (LOW)"));
}

void Weichensteuerung::setFahrstrasse(SystemState fahrstrasse) {
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, false);  // W2â†’
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, true);   // W6â†‘
            setWeiche(7, false);  // W7â†’
            break;

        case SystemState::STATE_D2:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, true);   // W2â†‘
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, true);   // W6â†‘
            setWeiche(7, false);  // W7â†’
            break;

        case SystemState::STATE_D3:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, false);  // W2â†’
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, false);  // W6â†’
            setWeiche(7, false);  // W7â†’
            break;

        case SystemState::STATE_D4:
            setWeiche(1, true);   // W1â†‘
            setWeiche(2, false);  // W2â†’
            setWeiche(3, false);  // W3â†’
            setWeiche(4, true);   // W4â†‘
            setWeiche(5, false);  // W5â†’
            setWeiche(6, false);  // W6â†’
            setWeiche(7, true);   // W7â†‘
            break;

        default:
            handleError("UngÃ¼ltige Fahrstrasse");
            break;
    }
}

void Weichensteuerung::updateWeichenImpulse() {
    unsigned long currentMillis = millis();
    
    for (int i = 0; i < ANZAHL_WEICHEN; i++) {
        if (weichenStatus[i].aktiv) {
            // PrÃ¼fen ob Impulsdauer abgelaufen
            if (currentMillis - weichenStatus[i].startTime >= IMPULS_DAUER) {
                uint8_t pin = getWeichenPin(i + 1, weichenStatus[i].abzweig);
                
                // Relais ausschalten (HIGH)
                digitalWrite(pin, HIGH);
                weichenStatus[i].aktiv = false;
                weichenStatus[i].schalten = false;

                Serial.print(F("Weiche "));
                Serial.print(i + 1);
                Serial.println(F(": Impuls beendet (Relais HIGH)"));
            }
        }
    }
}

uint8_t Weichensteuerung::getWeichenPin(uint8_t weichenNr, bool abzweig) const {
    if (!validateWeichenNr(weichenNr)) return 255;
    
    // Basis-Pin fÃ¼r diese Weiche (erste Weiche beginnt bei Pin 10)
    uint8_t basePin = 10 + ((weichenNr - 1) * 2);
    
    // FÃ¼r Geradeaus den nÃ¤chsten Pin nehmen
    return basePin + (abzweig ? 0 : 1);
}

bool Weichensteuerung::validateWeichenNr(uint8_t weichenNr) const {
    return (weichenNr >= 1 && weichenNr <= ANZAHL_WEICHEN);
}

void Weichensteuerung::handleError(const char* message) const {
    Serial.print(F("ERROR Weichensteuerung: "));
    Serial.println(message);
}



# Datei: include\Haltepunktsteuerung.h

// include/Haltepunktsteuerung.h
#ifndef HALTEPUNKTSTEUERUNG_H
#define HALTEPUNKTSTEUERUNG_H

#include "PinConfig.h"
#include <Arduino.h>

// VorwÃ¤rtsdeklaration
enum class SystemState;

class Haltepunktsteuerung {
public:
    Haltepunktsteuerung();

    // Hauptfunktionen
    void setHaltepunkte(SystemState state);
    void processHaltepunkte();
    
    // Status-Funktionen
    bool isHaltepunktGruen(uint8_t nummer) const;
    void setHaltepunktGruen(uint8_t nummer, bool aktiv);
    
    // Hilfsfunktionen fÃ¼r Status und Debug
    void printHaltepunktStatus() const;
    bool validateHaltepunkt(uint8_t nummer) const;

private:
    static constexpr uint8_t ANZAHL_HALTEPUNKTE = 11;
    
    // ZustÃ¤nde der Haltepunkte fÃ¼r C und D
    static const bool haltepunkteZustaende[2][ANZAHL_HALTEPUNKTE];
    
    // Aktueller Status der grÃ¼nen LEDs
    bool haltepunktStatus[ANZAHL_HALTEPUNKTE];

    // Private Hilfsfunktionen
    uint16_t readExtender(uint8_t addr) const;
    bool writeExtender(uint8_t addr, uint16_t data) const;
    bool setHaltepunktLED(uint8_t nummer, bool aktiv);
    void handleError(const char* message) const;

    // I2C Hilfsfunktionen
    bool checkI2CResponse(uint8_t address) const;
    void waitForI2C() const;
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
    uint8_t number;              // Pin-Nummer auf dem GerÃ¤t
    DeviceType deviceType;       // GerÃ¤tetyp (RP2040 oder Extender)
    uint8_t extenderAddress;     // I2C-Adresse (0 fÃ¼r RP2040)
    PinGroup group;              // Pin-Gruppe
    bool isOutput;               // Ausgang (true) oder Eingang (false)
    const char* name;            // Pin-Name fÃ¼r Referenzierung
    const char* description;     // Beschreibung

    Pin(uint8_t num, DeviceType type, uint8_t addr, PinGroup grp, bool out, 
        const char* n, const char* desc = nullptr)
        : number(num), deviceType(type), extenderAddress(addr), group(grp),
          isOutput(out), name(n), description(desc) {}
};

class PinConfig {
public:
    // Hauptfunktionen
    static bool initializePins();
    static bool initializeExpanders();
    static bool isButtonPressed(const char* name);
    static void setLED(const char* name, bool state);
    static uint8_t getPinNumber(const char* name);

    // I2C Funktionen
    static uint16_t readExtender(uint8_t address);
    static bool writeExtender(uint8_t address, uint16_t data);

    // Debug Funktionen
    static void printPinStatus();
    static const char* getPinDescription(const char* name);

private:
    static constexpr uint8_t TOTAL_PINS = 61;
    static Pin pins[TOTAL_PINS];

    // I2C Adressen der Extender
    static constexpr uint8_t EXTENDER1_ADDR = 0x20; // Input Haltepunkte "grÃ¼n"
    static constexpr uint8_t EXTENDER2_ADDR = 0x21; // Input Haltepunkte "rot"
    static constexpr uint8_t EXTENDER3_ADDR = 0x22; // Output LEDs

    // Extender Status
    static uint16_t extenderState[3];
    
    // Cache fÃ¼r den letzten bekannten Status
    static uint32_t lastExtenderRead[3];
    static constexpr uint32_t EXTENDER_READ_INTERVAL = 10; // ms

    // Private Hilfsfunktionen
    static const Pin* getPinByName(const char* name);
    static bool setupPinModes();
    static bool setupExtenders();
    static bool validatePin(const Pin* pin);
    
    // I2C Hilfsfunktionen
    static bool waitForI2C();
    static bool checkI2CResponse(uint8_t address);
    
    // Fehlerbehandlung
    static void handleError(const char* message);
};

// Inline Hilfsfunktionen
inline bool isValidExtenderAddress(uint8_t addr) {
    return (addr == 0x20 || addr == 0x21 || addr == 0x22);
}

#endif // PINCONFIG_H



# Datei: include\StateManager.h

// include/StateManager.h
#ifndef STATEMANAGER_H
#define STATEMANAGER_H

// SystemzustÃ¤nde
enum class SystemState {
    STATE_C,    // Grundzustand
    STATE_D,    // Betriebszustand
    STATE_D1,   // Fahrstrasse 1
    STATE_D2,   // Fahrstrasse 2
    STATE_D3,   // Fahrstrasse 3
    STATE_D4    // Fahrstrasse 4
};

class StateManager {
public:
    // Konstruktor initialisiert im Grundzustand
    StateManager();
    
    // Zustandsverwaltung
    SystemState getCurrentState() const;
    void setState(SystemState newState);
    
    // Hilfsfunktionen
    const char* getStateName() const;
    bool isOperatingState() const;  // PrÃ¼ft ob im Betriebszustand (D, D1-D4)
    bool isDrivingRoute() const;    // PrÃ¼ft ob Fahrstrasse aktiv (D1-D4)
    
    // Event Handler
    void onStateChange(SystemState oldState, SystemState newState);
    
private:
    SystemState currentState;
    unsigned long lastStateChange;  // Zeitpunkt der letzten ZustandsÃ¤nderung
    
    // Validierung
    bool isValidStateTransition(SystemState oldState, SystemState newState) const;
    void logStateTransition(SystemState oldState, SystemState newState) const;
};

#endif // STATEMANAGER_H



# Datei: include\Utilities.h

// include/Utilities.h
#ifndef UTILITIES_H
#define UTILITIES_H

#include <Arduino.h>

// LED Steuerung
struct LED {
    static constexpr uint8_t HEARTBEAT_PIN = LED_BUILTIN;
    static constexpr unsigned long HEARTBEAT_INTERVAL = 500; // 500ms
};

// I2C Konfiguration
struct I2C {
    static constexpr uint32_t CLOCK_SPEED = 100000;  // 100 kHz
    static constexpr uint8_t SDA_PIN = 4;
    static constexpr uint8_t SCL_PIN = 5;
    static constexpr unsigned long TIMEOUT = 100;     // 100ms Timeout
};

// Debounce Konfiguration
struct Debounce {
    static constexpr unsigned long DELAY = 50;        // 50ms
};

// Weichensteuerung
struct Weichen {
    static constexpr unsigned long IMPULS_DAUER = 1000; // 1s
    static constexpr uint8_t ANZAHL = 7;
};

// Haltepunkte
struct Haltepunkte {
    static constexpr uint8_t ANZAHL = 11;
};

class Utilities {
public:
    // Debounce-Funktion fÃ¼r Taster
    static bool debounceButton(bool currentState, bool& lastState, 
                             unsigned long& lastDebounceTime);

    // Timeout-Funktion
    static bool checkTimeout(unsigned long startTime, unsigned long timeout);

    // I2C Hilfsfunktionen
    static bool waitForI2C();
    static bool checkI2CResponse(uint8_t address);
    
    // LED Steuerung
    static void toggleLED(uint8_t pin);
    static void blinkLED(uint8_t pin, uint8_t times, unsigned long duration);

    // Debug Funktionen
    static void printTimestamp();
    static void printHex(uint8_t value);
    static void printBinary(uint16_t value);
    
private:
    // Verhindere Instanziierung
    Utilities() = delete;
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

// Weichenstatus
struct WeicheStatus {
    bool schalten;           // Weiche soll geschaltet werden
    bool abzweig;            // true = Abzweig (â†‘), false = Geradeaus (â†’)
    unsigned long startTime; // Startzeit des Schaltimpulses
    bool aktiv;              // Impuls aktiv
    
    WeicheStatus() : schalten(false), abzweig(false), startTime(0), aktiv(false) {}
};

class Weichensteuerung {
public:
    Weichensteuerung();
    
    // Hauptfunktionen
    void update();  // Muss regelmÃ¤ÃŸig aufgerufen werden
    void setWeichenzustandC();  // Setzt Grundzustand
    void setWeichenzustandD();  // Setzt Betriebszustand
    
    // Fahrstrassen-Steuerung
    void setFahrstrasseD1();
    void setFahrstrasseD2();
    void setFahrstrasseD3();
    void setFahrstrasseD4();

    // Status-Abfragen
    bool isWeicheAktiv(uint8_t weichenNr) const;
    bool isWeicheAbzweig(uint8_t weichenNr) const;
    bool isAnyWeicheAktiv() const;

private:
    static constexpr unsigned long IMPULS_DAUER = 1000; // 1 Sekunde
    static constexpr uint8_t ANZAHL_WEICHEN = 7;
    
    // Weichenstatus-Array
    WeicheStatus weichenStatus[ANZAHL_WEICHEN];
    
    // Private Hilfsfunktionen
    void setWeiche(uint8_t weichenNr, bool abzweig);
    void setFahrstrasse(SystemState fahrstrasse);
    void updateWeichenImpulse();
    
    // Pin-Mapping Hilfsfunktionen
    uint8_t getWeichenPin(uint8_t weichenNr, bool abzweig) const;
    bool validateWeichenNr(uint8_t weichenNr) const;
    
    // Fehlerbehandlung
    void handleError(const char* message) const;
};

#endif // WEICHENSTEUERUNG_H



# Datei: platformio.ini

[env:pico]
platform = https://github.com/maxgerhardt/platform-raspberrypi.git
board = rpipico
framework = arduino
monitor_speed = 115200

; Build flags
build_flags =
    -std=gnu++17
    -I include
    -I src
    -fexceptions
    -DDEBUG                  ; Debug-Ausgaben aktivieren
    -DSERIAL_DEBUG_ENABLED  ; Serielle Debug-Ausgaben aktivieren
    -DI2C_BUFFER_LENGTH=256 ; I2C Puffer vergrÃ¶ÃŸern
    
; Library Dependencies
lib_deps =
    Wire ; I2C Kommunikation

; Upload Protocol
upload_protocol = picoprobe
debug_tool = picoprobe

; Monitor Filter
monitor_filters = 
    time       ; Zeitstempel hinzufÃ¼gen
    colorize   ; Farbige Ausgabe
    debug      ; Debug-Ausgaben formatieren

; Build Type spezifische Konfigurationen
[env:pico_debug]
build_type = debug
build_flags = 
    ${env:pico.build_flags}
    -g3                     ; Maximale Debug-Informationen
    -O0                     ; Keine Optimierung
    -DDEBUG_LEVEL=3        ; AusfÃ¼hrliche Debug-Ausgaben

[env:pico_release]
build_type = release
build_flags = 
    ${env:pico.build_flags}
    -O3                     ; Maximale Optimierung
    -DNDEBUG               ; Debug-Ausgaben deaktivieren
    -DSERIAL_DEBUG_ENABLED=0

; Custom Scripts
extra_scripts = 
    pre:scripts/version.py  ; Versionsnummer generieren

; Serial Monitor spezifische Einstellungen
[monitor]
port = auto                 ; Automatische Port-Erkennung
rts = 0                     ; RTS deaktivieren
dtr = 0                     ; DTR deaktivieren



