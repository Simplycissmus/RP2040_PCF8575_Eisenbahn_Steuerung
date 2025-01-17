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
    }
    // Initialize switchedPinLog
    for(int i = 0; i < MAX_LOG_SIZE; i++) {
        switchedPinLog[i] = "";
    }
}

// Update-Methode: Wird regelmäßig im loop() aufgerufen
void Weichensteuerung::update() {
    unsigned long currentMillis = millis();
    for (int i = 0; i < 7; i++) {
        if (weichenStatus[i].aktiv) {
            // Prüfen, ob die Impulsdauer abgelaufen ist
            if (currentMillis - weichenStatus[i].startTime >= 1000) {
                uint8_t abzweigPin = 8 + i * 2;
                uint8_t geradeausPin = 9 + i * 2;
                uint8_t pin = weichenStatus[i].abzweig ? abzweigPin : geradeausPin;

                // Relais zurück auf LOW = inaktiv
                digitalWrite(pin, LOW);
                weichenStatus[i].aktiv = false;

                // Debug-Ausgabe (optional aktivieren)
                // Serial.print("Weiche ");
                // Serial.print(i + 1);
                // Serial.println(": Impuls beendet (Relais auf LOW).");
            }
        }
    }
}

// Methoden zur Fahrstraße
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
    // Definiere, welche Weichen durch Button C geschaltet werden sollen
    // Beispiel: Weichen 1 und 3 auf Abzweig
    setWeiche(1, true);  // Weiche 1 Abzweig
    setWeiche(3, true);  // Weiche 3 Abzweig
}

void Weichensteuerung::setStateD() {
    // Definiere, welche Weichen durch Button D geschaltet werden sollen
    // Beispiel: Weichen 2 und 4 auf Geradeaus
    setWeiche(2, false); // Weiche 2 Geradeaus
    setWeiche(4, false); // Weiche 4 Geradeaus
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
    const Pin* pinInfo = PinConfig::getPinByNumber(pin);
    if(pinInfo) {
        logSwitchedPin(pinInfo->name);
    } else {
        logSwitchedPin("Unknown Pin");
    }

    // Debug-Ausgabe (optional aktivieren)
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

// Gibt die letzten geschalteten Pins als String zurück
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

// Fahrstraße setzen => Weichen gemäß Matrix
void Weichensteuerung::setFahrstrasse(SystemState fahrstrasse) {
    // Hier setzt du die Weichen basierend auf der gewünschten Fahrstraße
    switch (fahrstrasse) {
        case SystemState::STATE_D1:
            setWeiche(1, true);    // W1↑
            setWeiche(2, false);   // W2→
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, true);    // W6↑
            setWeiche(7, false);   // W7→
            break;

        case SystemState::STATE_D2:
            setWeiche(1, true);    // W1↑
            setWeiche(2, true);    // W2↑
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, true);    // W6↑
            setWeiche(7, false);   // W7→
            break;

        case SystemState::STATE_D3:
            setWeiche(1, true);    // W1↑
            setWeiche(2, false);   // W2→
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, false);   // W6→
            setWeiche(7, false);   // W7→
            break;

        case SystemState::STATE_D4:
            setWeiche(1, true);    // W1↑
            setWeiche(2, false);   // W2→
            setWeiche(3, false);   // W3→
            setWeiche(4, true);    // W4↑
            setWeiche(5, false);   // W5→
            setWeiche(6, false);   // W6→
            setWeiche(7, true);    // W7↑
            break;

        default:
            break;
    }
}
