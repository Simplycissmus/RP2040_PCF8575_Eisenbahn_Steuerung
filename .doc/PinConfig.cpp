#include "PinConfig.h"
#include <set>

// Initialisiere statische Mitglieder
std::map<PinGroup, std::vector<const Pin*>> PinConfig::groupPinMap;
std::map<std::string, const Pin*> PinConfig::pinNameMap;

// Validierung der Pin-Konfiguration
bool PinConfig::validateConfiguration() {
    // Beispielhafte Validierungslogik: Überprüfe eindeutige Pin-Namen und gültige deviceId
    std::set<std::string> names;
    bool isValid = true;

    for (const auto& pin : DEFAULT_PINS) {
        // Überprüfe auf eindeutige Namen
        if (names.find(pin.name) != names.end()) {
            Serial.print(F("Duplicate pin name found: "));
            Serial.println(pin.name);
            isValid = false;
        } else {
            names.insert(pin.name);
        }

        // Debug-Ausgaben für deviceId und erwartete IDs
        Serial.print(F("Checking device ID for pin "));
        Serial.print(pin.name);
        Serial.print(F(": "));
        Serial.print(pin.deviceId, HEX);
        Serial.print(F(" against Devices::RP2040.id=0x"));
        Serial.print(Devices::RP2040.id, HEX);
        Serial.print(F(", Devices::EXT1.id=0x"));
        Serial.print(Devices::EXT1.id, HEX);
        Serial.print(F(", Devices::EXT2.id=0x"));
        Serial.print(Devices::EXT2.id, HEX);
        Serial.print(F(", Devices::EXT3.id=0x"));
        Serial.println(Devices::EXT3.id, HEX);

        // Überprüfe auf gültige deviceId
        if (pin.deviceId != Devices::RP2040.id &&
            pin.deviceId != Devices::EXT1.id &&
            pin.deviceId != Devices::EXT2.id &&
            pin.deviceId != Devices::EXT3.id) {
            Serial.print(F("Invalid device ID for pin "));
            Serial.println(pin.name);
            isValid = false;
        }
    }

    return isValid;
}

// Generiere Pin-Maps für Gruppierung und Namenssuche
void PinConfig::generatePinMaps() {
    for (const auto& pin : DEFAULT_PINS) {
        groupPinMap[pin.group].push_back(&pin);
        pinNameMap[pin.name] = &pin;
    }
}

// Überprüfe, ob ein Pin gültig ist
bool PinConfig::isValidPin(const Pin& pin) {
    return pinNameMap.find(pin.name) != pinNameMap.end();
}

// Erhalte einen Pin anhand seines Namens
const Pin* PinConfig::getPinByName(const char* name) {
    auto it = pinNameMap.find(name);
    if (it != pinNameMap.end()) {
        return it->second;
    }
    Serial.print(F("Pin not found: "));
    Serial.println(name);
    return nullptr;
}

// Erhalte alle Pins in einer bestimmten Gruppe
std::vector<const Pin*> PinConfig::getPinsInGroup(PinGroup group) {
    if (groupPinMap.find(group) != groupPinMap.end()) {
        return groupPinMap[group];
    }
    return {};
}

// Drucke die Pin-Konfiguration
void PinConfig::printPinConfiguration() {
    Serial.println(F("Pin Configuration:"));
    for (const auto& pin : DEFAULT_PINS) {
        Serial.print(F("Name: "));
        Serial.print(pin.name);
        Serial.print(F(", Number: "));
        Serial.print(pin.number);
        Serial.print(F(", Device ID: 0x"));
        Serial.print(pin.deviceId, HEX);
        Serial.print(F(", Group: "));
        switch (pin.group) {
            case PinGroup::OPERATING_MODE:
                Serial.print(F("OPERATING_MODE"));
                break;
            case PinGroup::MAIN_CONTROL:
                Serial.print(F("MAIN_CONTROL"));
                break;
            case PinGroup::SWITCHES:
                Serial.print(F("SWITCHES"));
                break;
            case PinGroup::STOP_POINTS:
                Serial.print(F("STOP_POINTS"));
                break;
            case PinGroup::STATUS_LEDS:
                Serial.print(F("STATUS_LEDS"));
                break;
            default:
                Serial.print(F("UNKNOWN"));
        }
        Serial.print(F(", Is Output: "));
        Serial.println(pin.isOutput ? F("Yes") : F("No"));
    }
}

// Beispiel: PinConfig.cpp (relevanter Teil in validatePinMappings)

std::vector<std::string> PinConfig::validatePinMappings() {
    std::vector<std::string> errorMessages;
    bool valid = true;

    // Liste aller zwingend benötigten Pins
    const char* requiredPins[] = {
        // Betriebsmodus LEDs
        "LED_C", "LED_D", "LED_D1", "LED_D2", "LED_D3", "LED_D4",
        // Betriebsmodus Taster
        "T_C", "T_D", "T_D1", "T_D2", "T_D3", "T_D4",
        // Hauptrelais
        "RL1", "RL2",
        // Weichenrelais (ALLE mit _RIGHT, nicht _RIGH)
        "R_W1_UP", "R_W1_RIGHT", 
        "R_W2_UP", "R_W2_RIGHT",
        "R_W3_UP", "R_W3_RIGHT",
        "R_W4_UP", "R_W4_RIGHT",
        "R_W5_UP", "R_W5_RIGHT",
        "R_W6_UP", "R_W6_RIGHT",
        "R_W7_UP", "R_W7_RIGHT"
    };

    Serial.println(F("\nValidiere Pin-Zuordnungen..."));

    // Pin-Existenz checken
    for (const auto& pinName : requiredPins) {
        const Pin* pin = getPinByName(pinName);
        if (!pin) {
            char message[100];
            snprintf(message, sizeof(message), 
                     "FEHLER: Erforderlicher Pin nicht gefunden: %s", pinName);
            errorMessages.push_back(message);
            valid = false;
        } else {
            Serial.print(F("Pin gefunden: "));
            Serial.print(pinName);
            Serial.print(F(" auf Gerät 0x"));
            Serial.print(pin->deviceId, HEX);
            Serial.print(F(", Nummer: "));
            Serial.println(pin->number);
        }
    }

    // Validiere Geräte-IDs
    for (const auto& pin : DEFAULT_PINS) {
        bool validDevice = false;
        switch(pin.deviceId) {
            case Devices::RP2040.id:
            case Devices::EXT1.id:
            case Devices::EXT2.id:
            case Devices::EXT3.id:
                validDevice = true;
                break;
            default:
                validDevice = false;
        }

        if (!validDevice) {
            char message[100];
            snprintf(message, sizeof(message), "FEHLER: Ungültige Geräte-ID 0x%02X für Pin %s", pin.deviceId, pin.name);
            errorMessages.push_back(message);
            valid = false;
        }
    }

    // Prüfe auf Pin-Nummer-Konflikte pro Gerät
    for (const auto& dev : {Devices::RP2040, Devices::EXT1, Devices::EXT2, Devices::EXT3}) {
        std::vector<uint8_t> usedPins;
        for (const auto& pin : DEFAULT_PINS) {
            if (pin.deviceId == dev.id) {
                for (auto usedPin : usedPins) {
                    if (pin.number == usedPin) {
                        char message[100];
                        snprintf(message, sizeof(message), "FEHLER: Doppelte Pin-Nummer %d auf Gerät 0x%02X für Pin %s", pin.number, dev.id, pin.name);
                        errorMessages.push_back(message);
                        valid = false;
                    }
                }
                usedPins.push_back(pin.number);
            }
        }
    }

    if (valid) {
        Serial.println(F("Pin-Validierung erfolgreich!"));
    } else {
        Serial.println(F("Pin-Validierung fehlgeschlagen!"));
    }

    return errorMessages;
}
