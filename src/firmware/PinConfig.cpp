// src/firmware/PinConfig.cpp — pin table for CarrierBoardV2.3 (ESP32-S3).
//
// The standalone build loads pins_config_embedded.cpp, checked against the PCB by test/layout.py.

#include "PinConfig.h"
#include "PulseCutoff.h"
#include <ArduinoJson.h>
#include <string.h>
#include <pgmspace.h>

uint16_t PinConfig::expanderOutputShadow[3] = { 0xFFFF, 0xFFFF, 0xFFFF };
Pin PinConfig::pins[PinConfig::TOTAL_PINS];
uint8_t PinConfig::pinsLen = 0;

extern const char PINS_CONFIG_JSON[] PROGMEM;

// ---------------------------------------------------------------------------
// Helpers — JSON shape conversion (matches config/pins.json schema)
// ---------------------------------------------------------------------------

static PinGroup parseGroup(const char* g) {
    if (!g) return PinGroup::OPERATING_MODE;
    if (strcmp(g, "OPERATING_MODE") == 0) return PinGroup::OPERATING_MODE;
    if (strcmp(g, "MAIN_CONTROL")   == 0) return PinGroup::MAIN_CONTROL;
    if (strcmp(g, "SWITCHES")       == 0) return PinGroup::SWITCHES;
    if (strcmp(g, "STOP_POINTS")    == 0) return PinGroup::STOP_POINTS;
    if (strcmp(g, "STATUS_LEDS")    == 0) return PinGroup::STATUS_LEDS;
    return PinGroup::OPERATING_MODE;
}

// Translate the JSON `pin.device` field to a PCF8575 I2C address. The JSON
// uses logical IDs ("U1"=0x20, "U2"=0x21, "U4"=0x22) — same mapping as the
// V1 firmware static table.
static uint8_t deviceToAddr(const char* dev) {
    if (!dev) return 0x00;
    if (strcmp(dev, "U1") == 0) return 0x20;
    if (strcmp(dev, "U2") == 0) return 0x21;
    if (strcmp(dev, "U4") == 0) return 0x22;
    return 0x00;
}

bool PinConfig::loadFromJson(const String& json, String* outError) {
    // Parse — pins.json is ~10 KB minified, so we need a sizable doc.
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, json);
    if (err) {
        if (outError) *outError = String("json parse: ") + err.c_str();
        return false;
    }
    JsonArray sigs = doc["signals"].as<JsonArray>();
    if (sigs.isNull()) {
        if (outError) *outError = "missing 'signals' array";
        return false;
    }

    // Build a temporary table; only swap into `pins[]` if the whole thing
    // parses cleanly so a malformed mid-array row can't leave the firmware
    // half-initialised.
    Pin tmp[TOTAL_PINS];
    uint8_t tmpLen = 0;

    for (JsonObject s : sigs) {
        if (tmpLen >= TOTAL_PINS) {
            if (outError) *outError = "too many signals";
            return false;
        }
        const char* name = s["name"] | (const char*)nullptr;
        const char* dir  = s["direction"] | (const char*)nullptr;
        const char* grp  = s["group"] | (const char*)nullptr;
        const char* desc = s["description"] | "";
        if (!name || !dir || !grp) {
            if (outError) *outError = String("missing required field on signal #") + tmpLen;
            return false;
        }
        JsonObject pin = s["pin"].as<JsonObject>();
        if (pin.isNull()) {
            if (outError) *outError = String("missing pin on signal: ") + name;
            return false;
        }
        const char* device = pin["device"] | (const char*)nullptr;
        if (!device) {
            if (outError) *outError = String("missing pin.device on signal: ") + name;
            return false;
        }

        bool isOutput = (strcmp(dir, "output") == 0);
        Pin& p = tmp[tmpLen++];
        p.group = parseGroup(grp);
        p.isOutput = isOutput;
        p.name = String(name);
        p.description = String(desc);

        if (strcmp(device, "mcu") == 0) {
            // ESP32-S3 GPIO direct
            int gpio = pin["gpio"] | -1;
            if (gpio < 0) {
                if (outError) *outError = String("missing pin.gpio on signal: ") + name;
                return false;
            }
            p.deviceType = DeviceType::ESP32_GPIO;
            p.extenderAddress = 0x00;
            p.number = (uint8_t)gpio;
        } else {
            // PCF8575 expander — JSON uses 0-based bits; internal Pin.number is 1-based.
            uint8_t addr = deviceToAddr(device);
            if (addr == 0) {
                if (outError) *outError = String("unknown pin.device on signal: ") + name;
                return false;
            }
            int bit = pin["bit"] | -1;
            if (bit < 0 || bit > 15) {
                if (outError) *outError = String("invalid pin.bit on signal: ") + name;
                return false;
            }
            p.deviceType = DeviceType::EXTENDER;
            p.extenderAddress = addr;
            p.number = (uint8_t)(bit + 1);
        }
    }

    // Commit the new table.
    for (uint8_t i = 0; i < tmpLen; i++) pins[i] = tmp[i];
    // Clear any stale tail rows (defensive — they're already default-constructed
    // but explicit zeroing makes get*ByName/Number bounds clean).
    for (uint8_t i = tmpLen; i < TOTAL_PINS; i++) pins[i] = Pin();
    pinsLen = tmpLen;
    return true;
}

bool PinConfig::loadFromBundledDefault(String* outError) {
    // Copy from PROGMEM into a String (~10 KB) — needed because
    // ArduinoJson can't deserialise directly from a flash pointer on
    // ESP32-S3 with the safe-stream APIs.
    size_t len = strlen_P(PINS_CONFIG_JSON);
    String s;
    s.reserve(len + 1);
    for (size_t i = 0; i < len; i++) s += (char)pgm_read_byte(PINS_CONFIG_JSON + i);
    return loadFromJson(s, outError);
}

uint8_t PinConfig::pinCount() { return pinsLen; }

// ---------------------------------------------------------------------------
// Initialization
// ---------------------------------------------------------------------------

void PinConfig::initializePins() {
    setupPinModes();
}

void PinConfig::initializeExpanders() {
    setupExpandersInternal();
}

void PinConfig::setupPinModes() {
    for (uint8_t i = 0; i < pinsLen; i++) {
        const Pin& p = pins[i];
        if (p.deviceType != DeviceType::ESP32_GPIO) continue;

        if (p.isOutput) {
            pinMode(p.number, OUTPUT);
            if (p.group == PinGroup::STATUS_LEDS) {
                // Mode LEDs: active LOW → HIGH = off at boot
                digitalWrite(p.number, HIGH);
            } else {
                // Relays + Weichen: HIGH = active → LOW at boot (inactive)
                digitalWrite(p.number, LOW);
            }
        } else {
            pinMode(p.number, INPUT_PULLUP);
        }
    }
}

void PinConfig::setupExpandersInternal() {
    // Initialize all three PCF8575 outputs to 0xFFFF (released, weak pull-up).
    // This is required because PCF8575 quasi-bidirectional pins must be HIGH
    // to be used as inputs (V1 firmware does the same).
    const uint8_t addrs[3] = { 0x20, 0x21, 0x22 };
    for (int i = 0; i < 3; i++) {
        expanderOutputShadow[i] = 0xFFFF;
        Wire.beginTransmission(addrs[i]);
        Wire.write(0xFF);
        Wire.write(0xFF);
        Wire.endTransmission();
        delay(5);
    }
}

// ---------------------------------------------------------------------------
// Read/write helpers
// ---------------------------------------------------------------------------

int PinConfig::expanderIndexForAddress(uint8_t addr) {
    switch (addr) {
        case 0x20: return 0;
        case 0x21: return 1;
        case 0x22: return 2;
        default:   return -1;
    }
}

uint16_t PinConfig::readExpander(uint8_t addr) {
    Wire.requestFrom(addr, (uint8_t)2);
    if (Wire.available() < 2) return 0xFFFF;
    uint8_t lo = Wire.read();
    uint8_t hi = Wire.read();
    return ((uint16_t)hi << 8) | lo;
}

uint16_t PinConfig::getExpanderOutputShadow(uint8_t addr) {
    int idx = expanderIndexForAddress(addr);
    if (idx < 0) return 0xFFFF;
    return expanderOutputShadow[idx];
}

void PinConfig::writeExpanderShadow(uint8_t addr, uint16_t v) {
    int idx = expanderIndexForAddress(addr);
    if (idx >= 0) expanderOutputShadow[idx] = v;
    Wire.beginTransmission(addr);
    Wire.write((uint8_t)(v & 0xFF));
    Wire.write((uint8_t)(v >> 8));
    Wire.endTransmission();
}

bool PinConfig::isButtonPressed(const char* name) {
    const Pin* p = getPinByName(name);
    if (!p) {
        Serial.print(F("[PinConfig] unknown pin: "));
        Serial.println(name);
        return false;
    }
    if (p->deviceType == DeviceType::ESP32_GPIO) {
        return digitalRead(p->number) == LOW;
    }
    // Expander: read live, no shadow (the input *is* the bus state).
    uint16_t state = readExpander(p->extenderAddress);
    if (state == 0xFFFF) return false;
    return (state & ((uint16_t)1 << (p->number - 1))) == 0;
}

bool PinConfig::digitalReadByName(const char* name) {
    const Pin* p = getPinByName(name);
    if (!p) return false;
    if (p->deviceType == DeviceType::ESP32_GPIO) {
        return digitalRead(p->number);
    }
    uint16_t state = readExpander(p->extenderAddress);
    return (state >> (p->number - 1)) & 1;
}

void PinConfig::setLED(const char* name, bool state) {
    const Pin* p = getPinByName(name);
    if (!p) {
        Serial.print(F("[PinConfig] unknown LED: "));
        Serial.println(name);
        return;
    }
    if (!p->isOutput) {
        Serial.print(F("[PinConfig] not an output: "));
        Serial.println(name);
        return;
    }

    if (p->deviceType == DeviceType::ESP32_GPIO) {
        // Active LOW: state==true → drive LOW (LED on)
        digitalWrite(p->number, state ? LOW : HIGH);
    } else {
        // Expander: bit=0 → LOW → LED on
        int idx = expanderIndexForAddress(p->extenderAddress);
        if (idx < 0) return;
        uint16_t cur = expanderOutputShadow[idx];
        uint16_t mask = (uint16_t)1 << (p->number - 1);
        if (state) cur &= ~mask;   // pull LOW = LED on
        else       cur |=  mask;   // release HIGH = LED off
        writeExpanderShadow(p->extenderAddress, cur);
    }
}

void PinConfig::setOutput(const char* name, bool state) {
    const Pin* p = getPinByName(name);
    if (!p) {
        Serial.print(F("[PinConfig] unknown output: "));
        Serial.println(name);
        return;
    }
    if (!p->isOutput) {
        Serial.print(F("[PinConfig] not an output: "));
        Serial.println(name);
        return;
    }
    if (p->group == PinGroup::STATUS_LEDS) {
        // Delegate to setLED() for LEDs (active-LOW handling).
        setLED(name, state);
        return;
    }
    if (p->deviceType == DeviceType::ESP32_GPIO) {
#ifdef CARRIER24
        if (p->group == PinGroup::SWITCHES) {
            cutoff.write(p->number, state);
            return;
        }
#endif
        digitalWrite(p->number, state ? HIGH : LOW);
    } else {
        // Generic expander output (not used by current logic, but keep symmetric)
        int idx = expanderIndexForAddress(p->extenderAddress);
        if (idx < 0) return;
        uint16_t cur = expanderOutputShadow[idx];
        uint16_t mask = (uint16_t)1 << (p->number - 1);
        if (state) cur |=  mask;
        else       cur &= ~mask;
        writeExpanderShadow(p->extenderAddress, cur);
    }
}

const Pin* PinConfig::getPinByName(const char* name) {
    if (!name) return nullptr;
    for (uint8_t i = 0; i < pinsLen; i++) {
        if (pins[i].name == name) return &pins[i];
    }
    return nullptr;
}

const Pin* PinConfig::getPinByNumber(uint8_t devicePinNumber) {
    for (uint8_t i = 0; i < pinsLen; i++) {
        if (pins[i].deviceType == DeviceType::ESP32_GPIO && pins[i].number == devicePinNumber) {
            return &pins[i];
        }
    }
    return nullptr;
}

bool PinConfig::toggleExpanderBit(uint8_t addr, uint8_t bit) {
    int idx = expanderIndexForAddress(addr);
    if (idx < 0 || bit > 15) return false;
    uint16_t cur = expanderOutputShadow[idx];
    cur ^= ((uint16_t)1 << bit);
    writeExpanderShadow(addr, cur);
    return true;
}

void PinConfig::resetExpander(uint8_t addr) {
    int idx = expanderIndexForAddress(addr);
    if (idx < 0) return;
    writeExpanderShadow(addr, 0xFFFF);
}

String PinConfig::getI2CStatus() {
    String s = "I2C Status: ";
    const uint8_t addrs[3] = { 0x20, 0x21, 0x22 };
    for (int i = 0; i < 3; i++) {
        Wire.beginTransmission(addrs[i]);
        bool ok = (Wire.endTransmission() == 0);
        s += "0x" + String(addrs[i], HEX) + ": " + (ok ? "OK" : "ERROR");
        if (i < 2) s += ", ";
    }
    return s;
}
