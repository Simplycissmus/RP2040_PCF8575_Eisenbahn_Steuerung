// The symbolic output names are shared with the ROM map.
#include "Weichensteuerung.h"

Weichensteuerung::Weichensteuerung() : logIndex(0) {
    for (int i = 0; i < 7; i++) {
        weichenStatus[i].schalten = false;
        weichenStatus[i].abzweig = false;
        weichenStatus[i].startTime = 0;
        weichenStatus[i].aktiv = false;
        weichenStatus[i].currentDirection = false;
    }
    for (int i = 0; i < MAX_LOG_SIZE; i++) switchedPinLog[i] = "";
}

void Weichensteuerung::update() {
    unsigned long now = millis();
    for (int i = 0; i < 7; i++) {
        if (!weichenStatus[i].aktiv) continue;
        if (now - weichenStatus[i].startTime >= 1000) {
            // Pulse done → drop the line that was raised.
            uint8_t weichenNr = i + 1;
            String pinName = "R_W" + String(weichenNr) + (weichenStatus[i].abzweig ? "↑" : "→");
            PinConfig::setOutput(pinName.c_str(), false);
            weichenStatus[i].aktiv = false;
            Serial.print(F("[Weiche "));
            Serial.print(weichenNr);
            Serial.println(F("] Impuls beendet"));
        }
    }
}

void Weichensteuerung::setWeiche(uint8_t weichenNr, bool abzweig) {
    if (weichenNr < 1 || weichenNr > 7) return;

    int idx = weichenNr - 1;

    // KRITISCH: vor dem Anheben des neuen Direction-Pins MUSS der
    // GEGENRICHTUNGS-Pin runter, sonst werden beide Spulen derselben
    // Weiche gleichzeitig bestromt — das ist ein elektrischer Kurzschluss
    // im Weichen-Antrieb (beide Spulen ziehen gegeneinander) und kann
    // Relais/Spule/Netzteil schädigen. Tritt v.a. bei schnellen State-
    // Übergängen auf (C → D → D2) wo update() den alten 1-s-Puls noch
    // nicht fallengelassen hat.
    String oppositePin = "R_W" + String(weichenNr) + (abzweig ? "→" : "↑");
    PinConfig::setOutput(oppositePin.c_str(), false);

    String pinName = "R_W" + String(weichenNr) + (abzweig ? "↑" : "→");

    // V1 behaviour: always reassert (allows re-firing the relay even if
    // the state machine already thinks we're at this position).
    PinConfig::setOutput(pinName.c_str(), true);

    weichenStatus[idx].schalten = true;
    weichenStatus[idx].abzweig = abzweig;
    weichenStatus[idx].startTime = millis();
    weichenStatus[idx].aktiv = true;
    weichenStatus[idx].currentDirection = abzweig;

    logSwitchedPin(pinName.c_str());

    Serial.print(F("[Weiche "));
    Serial.print(weichenNr);
    Serial.print(F("] Geschaltet auf "));
    Serial.println(abzweig ? F("Abzweig") : F("Geradeaus"));
}

bool Weichensteuerung::getCurrentDirection(uint8_t weichenNr) const {
    if (weichenNr < 1 || weichenNr > 7) return false;
    return weichenStatus[weichenNr - 1].currentDirection;
}

// Matrix 3.3 — literal copy from src/Weichensteuerung.cpp + Weichensteuerung.js.
void Weichensteuerung::setStateC() {
    Serial.println(F("[Weichensteuerung] Setze Grundzustand C"));
    setWeiche(1, false);
    setWeiche(2, false);
    setWeiche(3, false);
    setWeiche(4, false);
    setWeiche(5, false);
    setWeiche(6, true);
    setWeiche(7, false);
}

void Weichensteuerung::setStateD() {
    Serial.println(F("[Weichensteuerung] Setze Betriebszustand D"));
    setWeiche(1, true);
    setWeiche(2, false);
    setWeiche(3, false);
    setWeiche(4, true);
    setWeiche(5, false);
    setWeiche(6, true);
    setWeiche(7, false);
}

void Weichensteuerung::setFahrstrasseD1() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D1"));
    setWeiche(1, true);
    setWeiche(2, false);
    setWeiche(3, false);
    setWeiche(4, true);
    setWeiche(5, false);
    setWeiche(6, true);
    setWeiche(7, false);
}

void Weichensteuerung::setFahrstrasseD2() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D2"));
    setWeiche(1, true);
    setWeiche(2, true);
    setWeiche(3, false);
    setWeiche(4, true);
    setWeiche(5, false);
    setWeiche(6, true);
    setWeiche(7, false);
}

void Weichensteuerung::setFahrstrasseD3() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D3"));
    setWeiche(1, true);
    setWeiche(2, false);
    setWeiche(3, false);
    setWeiche(4, true);
    setWeiche(5, false);
    setWeiche(6, false);
    setWeiche(7, false);
}

void Weichensteuerung::setFahrstrasseD4() {
    Serial.println(F("[Weichensteuerung] Setze Fahrstraße D4"));
    setWeiche(1, true);
    setWeiche(2, false);
    setWeiche(3, false);
    setWeiche(4, true);
    setWeiche(5, false);
    setWeiche(6, false);
    setWeiche(7, true);
}

void Weichensteuerung::logSwitchedPin(const char* pinName) {
    if (logIndex < MAX_LOG_SIZE) {
        switchedPinLog[logIndex++] = String(pinName);
    } else {
        for (int i = 1; i < MAX_LOG_SIZE; i++) switchedPinLog[i-1] = switchedPinLog[i];
        switchedPinLog[MAX_LOG_SIZE-1] = String(pinName);
    }
}

void Weichensteuerung::getLastSwitchedPins(String& output) const {
    output = F("[Weichen] Letzte geschaltete Pins: ");
    for (int i = 0; i < MAX_LOG_SIZE; i++) {
        if (switchedPinLog[i].length() > 0) output += switchedPinLog[i] + ", ";
    }
    if (output.endsWith(", ")) output.remove(output.length()-2);
}
