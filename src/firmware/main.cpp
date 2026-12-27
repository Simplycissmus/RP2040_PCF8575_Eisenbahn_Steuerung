// CarrierBoard V2.3, standalone distribution. Physical keys and serial diagnostics.
// No network, saved overrides, remote actuation or update service.
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include "PinConfig.h"
#include "SystemState.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "ButtonHandler.h"
#include "StartupManager.h"
// --- Hardware constants (only the ones not in PinConfig) -------------------
constexpr uint8_t PIN_SDA    = 8;
constexpr uint8_t PIN_SCL    = 9;
constexpr uint8_t PIN_WS_DIN = 45;

// PCF8575 layout (must match PinConfig).
const uint8_t PCF_ADDRS[3]  = { 0x20, 0x21, 0x22 };
const char*   PCF_NAMES[3]  = { "HP_A", "HP_B", "LED" };
bool          pcf_present[3] = { false, false, false };

// WS2812
constexpr uint8_t WS_COUNT = 4;
Adafruit_NeoPixel ws(WS_COUNT, PIN_WS_DIN, NEO_GRB + NEO_KHZ800);
Weichensteuerung    weichensteuerung;
Haltepunktsteuerung haltepunktsteuerung;
StateManager        stateManager(weichensteuerung, haltepunktsteuerung);
ButtonHandler       buttonHandler(stateManager, haltepunktsteuerung);
StartupManager      startupManager;
unsigned long lastDebugTime = 0;
const unsigned long debugInterval = 1000;
String        lastButtonPress = "None";
const char* stateToString(SystemState s) {
    switch (s) {
        case SystemState::STATE_C:  return "C";
        case SystemState::STATE_D:  return "D";
        case SystemState::STATE_D1: return "D1";
        case SystemState::STATE_D2: return "D2";
        case SystemState::STATE_D3: return "D3";
        case SystemState::STATE_D4: return "D4";
        default:                    return "?";
    }
}

void scanI2C() {
    Serial.println(F("\n--- I2C scan @ 400 kHz on IO8/IO9 ---"));
    int found = 0;
    for (uint8_t a = 0x08; a < 0x78; ++a) {
        Wire.beginTransmission(a);
        if (Wire.endTransmission() == 0) {
            Serial.printf("  found 0x%02X\n", a);
            ++found;
        }
    }
    for (size_t i = 0; i < 3; ++i) {
        Wire.beginTransmission(PCF_ADDRS[i]);
        pcf_present[i] = (Wire.endTransmission() == 0);
        Serial.printf("  %-5s 0x%02X : %s\n", PCF_NAMES[i], PCF_ADDRS[i],
                      pcf_present[i] ? "OK" : "MISSING");
    }
    Serial.printf("  total devices: %d (expected: 3)\n", found);
}

void wsSetAll(uint32_t color) {
    for (int i = 0; i < WS_COUNT; ++i) ws.setPixelColor(i, color);
    ws.show();
}

void wsBootSweep() {
    Serial.println(F("\n--- WS2812B sweep on IO45 ---"));
    ws.begin();
    ws.setBrightness(40);
    const uint32_t cols[] = {
        Adafruit_NeoPixel::Color(255, 0, 0),
        Adafruit_NeoPixel::Color(0, 255, 0),
        Adafruit_NeoPixel::Color(0, 0, 255),
        Adafruit_NeoPixel::Color(255, 255, 255),
    };
    for (uint32_t c : cols) { wsSetAll(c); delay(300); }
    wsSetAll(0);
}
void setup() {
    Serial.begin(115200);
    delay(2500);  // give USB-CDC time to enumerate

    Serial.println(F("\n\n=================================================="));
    Serial.println(F(" === SYSTEM START ==="));
    Serial.println(F(" Stellwerk V2.3 — standalone firmware (ESP32-S3)"));
    Serial.println(F("=================================================="));
    Serial.printf(" free heap: %u B, sketch: %u B\n",
                  ESP.getFreeHeap(), ESP.getSketchSize());

    String err;
    if (!PinConfig::loadFromBundledDefault(&err)) {
        Serial.println(err);
        for (;;) delay(1000);
    }
    // Step 1 — Pins.
    Serial.println(F("1. Initialisiere Pins"));
    PinConfig::initializePins();
    buttonHandler.begin();  // attach Bounce2 — must happen after pinMode is safe

    // Step 2 — I2C.
    Serial.println(F("2. Starte I2C (IO8/IO9 @ 400 kHz)"));
    Wire.begin(PIN_SDA, PIN_SCL, 400000);
    // 10 ms Bus-Timeout: ein stuck-SDA (z.B. PCF hängt im NACK-State)
    // würde sonst Wire.requestFrom() unbegrenzt blockieren und damit
    // den loop() — Weichen-Pulse würden nicht mehr abgeschaltet.
    Wire.setTimeOut(10);
    scanI2C();

    // Step 3 — Expanders default + WS2812 sweep.
    Serial.println(F("3. Initialisiere Expander"));
    PinConfig::initializeExpanders();
    wsBootSweep();

    // Step 4 — LED test sequence.
    Serial.println(F("4. Starte LED-Sequenz"));
    startupManager.startSequence();
    stateManager.setState(SystemState::STATE_C);
    lastButtonPress = "T_C";  // synthetic — boot sequence

    Serial.println(F("=== SYSTEM BEREIT ==="));
}

void loop() {
    weichensteuerung.update();
    if (startupManager.isActive()) {
        startupManager.update();
        if (!startupManager.isActive()) {
            stateManager.setState(SystemState::STATE_C);
            Serial.println(F("[Startup] sequence complete → STATE_C"));
        }
    }
    // Mode buttons (Bounce2). Same pattern as V1: handle on falling edge.
    SystemState newState = buttonHandler.handleMainButtons();
    if (newState != SystemState::STATE_UNKNOWN) {
        stateManager.setState(newState);
        lastButtonPress = buttonHandler.getLastButtonPressed();
    }

    // Haltepunkt buttons (PCF8575 0x20/0x21)
    buttonHandler.handleHaltepunktButtons();

    // 5) Weichen pulse timing
    weichensteuerung.update();

    // 6) Periodic Serial debug
    unsigned long now = millis();
    if (now - lastDebugTime >= debugInterval) {
        lastDebugTime = now;
        Serial.print(F("[I2C] Letzte Taste gedrückt: "));
        Serial.println(lastButtonPress);
        String swInfo;
        weichensteuerung.getLastSwitchedPins(swInfo);
        Serial.println(swInfo);
        Serial.println(haltepunktsteuerung.getHaltepunktStatus());
        Serial.println(PinConfig::getI2CStatus());
        Serial.print(F("[State] "));
        Serial.print(stateToString(stateManager.getCurrentState()));
        Serial.print(F(" / fahrstrasseAktiv="));
        Serial.println(stateManager.isFahrstrasseAktiv() ? "true" : "false");
        Serial.println(F("================================="));
    }
}
