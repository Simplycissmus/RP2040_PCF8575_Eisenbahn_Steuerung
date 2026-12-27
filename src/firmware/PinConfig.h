// GPIO and expander mapping for CarrierBoard V2.3. See pins_config_embedded.cpp.
#ifndef FW_PINCONFIG_H
#define FW_PINCONFIG_H

#include <Arduino.h>
#include <Wire.h>

enum class PinGroup : uint8_t {
    OPERATING_MODE,
    MAIN_CONTROL,
    SWITCHES,
    STOP_POINTS,
    STATUS_LEDS
};

enum class DeviceType : uint8_t {
    ESP32_GPIO = 0,
    EXTENDER = 1
};

struct Pin {
    uint8_t number;              // GPIO (ESP32) or expander bit (1..16, matching V1 numbering)
    DeviceType deviceType;
    uint8_t extenderAddress;     // 0 for ESP32 directs
    PinGroup group;
    bool isOutput;
    // NOTE: name/description used to be `const char*` pointing at PROGMEM
    // string literals. Now that the table is loaded at runtime from JSON
    // we own heap-allocated strings — kept compatible with the existing
    // call sites by exposing a stable `c_str()` via String storage.
    String name;
    String description;

    Pin() : number(0), deviceType(DeviceType::ESP32_GPIO), extenderAddress(0),
            group(PinGroup::OPERATING_MODE), isOutput(false) {}

    Pin(uint8_t num, DeviceType type, uint8_t addr, PinGroup grp, bool out,
        const char* n, const char* desc = nullptr)
        : number(num), deviceType(type), extenderAddress(addr), group(grp),
          isOutput(out), name(n ? n : ""), description(desc ? desc : "") {}
};

class PinConfig {
public:
    // Load the pin table from a JSON document (the same shape as
    // the embedded map, { signals: [ { name, direction, group, pin: {device,gpio|bit}, ... } ] }).
    // On success: the pins[] table is replaced and pinMode is reapplied.
    // On failure (validation error, etc.) the previous table is left intact.
    // Returns true on success.
    static bool loadFromJson(const String& json, String* outError = nullptr);

    // Same, but reads from `PINS_CONFIG_JSON` (the bundled PROGMEM default).
    // The standalone build uses this as its only pin map.
    static bool loadFromBundledDefault(String* outError = nullptr);

    static void initializePins();
    static void initializeExpanders();

    // Number of pins currently loaded.
    static uint8_t pinCount();

    // Symbolic input read — true if button pressed (active LOW on both
    // ESP32 directs and on PCF8575 expander inputs).
    static bool isButtonPressed(const char* name);

    // Symbolic LED output (active LOW). Works for ESP32 directs (L_C, L_D)
    // and for expander outputs (L_xA, L_D1..L_D4).
    static void setLED(const char* name, bool state);

    // Generic digital write for any output pin by name. Logical convention:
    //   - Relays (RL1, RL2):   true → coil energized (HIGH on ESP32)
    //   - Weichen (R_Wn↑/→):   true → trigger asserted (HIGH on ESP32)
    //   - LEDs:                use setLED() instead — handles active-LOW.
    static void setOutput(const char* name, bool state);

    // Generic digital read by name (for direct ESP32 inputs).
    static bool digitalReadByName(const char* name);

    static const Pin* getPinByNumber(uint8_t devicePinNumber);
    static const Pin* getPinByName(const char* name);

    // I2C status string for the periodic debug print.
    static String getI2CStatus();

    // Returns the cached PCF output shadow for an address (or 0xFFFF).
    static uint16_t getExpanderOutputShadow(uint8_t addr);

    // Public so ButtonHandler can poll without re-issuing requestFrom for
    // every bit — same trick the V1 firmware used in handleHaltepunktButtons.
    static uint16_t readExpander(uint8_t addr);

    // Toggle a single output bit on a PCF8575. Updates the shadow so subsequent setLED calls stay
    // consistent. Returns false if address invalid.
    static bool toggleExpanderBit(uint8_t addr, uint8_t bit);

    // Force an entire expander output to 0xFFFF.
    static void resetExpander(uint8_t addr);

    // Logical maximum the firmware ever expects (61 today, with headroom for
    // future growth). loadFromJson() refuses to install more than this.
    static const uint8_t TOTAL_PINS = 96;

private:
    static Pin pins[TOTAL_PINS];
    static uint8_t pinsLen;

    // Output shadow registers for the three PCF8575s — needed because the
    // PCF8575 has no readable output latch. Mirrors the diag firmware's
    // pcf_output_state[] but indexed by address.
    static uint16_t expanderOutputShadow[3];

    static int expanderIndexForAddress(uint8_t addr);

    static void setupPinModes();
    static void setupExpandersInternal();

    static void writeExpanderShadow(uint8_t addr, uint16_t v);
};

#endif // FW_PINCONFIG_H
