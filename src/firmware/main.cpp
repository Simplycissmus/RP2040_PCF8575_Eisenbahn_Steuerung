// CarrierBoard V2.3 and V2.4, standalone distribution. Physical keys and serial diagnostics.
// No network, saved overrides, remote actuation or update service.
#include <Arduino.h>
#include <Wire.h>
#ifndef CARRIER24
#include <Adafruit_NeoPixel.h>
#endif
#include "PinConfig.h"
#include "SystemState.h"
#include "StateManager.h"
#include "Weichensteuerung.h"
#include "Haltepunktsteuerung.h"
#include "ButtonHandler.h"
#include "StartupManager.h"
#ifdef CARRIER24
#include "RouteGate.h"
#include "PulseCutoff.h"
#include <esp_task_wdt.h>
#endif
// --- Hardware constants (only the ones not in PinConfig) -------------------
constexpr uint8_t PIN_SDA    = 8;
constexpr uint8_t PIN_SCL    = 9;
#ifndef CARRIER24
constexpr uint8_t PIN_WS_DIN = 45;

#endif
// PCF8575 layout (must match PinConfig).
const uint8_t PCF_ADDRS[3]  = { 0x20, 0x21, 0x22 };
const char*   PCF_NAMES[3]  = { "HP_A", "HP_B", "LED" };
bool          pcf_present[3] = { false, false, false };

#ifndef CARRIER24
// WS2812
constexpr uint8_t WS_COUNT = 4;
Adafruit_NeoPixel ws(WS_COUNT, PIN_WS_DIN, NEO_GRB + NEO_KHZ800);
#endif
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

#ifndef CARRIER24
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
#endif
#ifdef CARRIER24
RouteGate routes;
PulseCutoff cutoff;

static bool busPresent() {
    for (uint8_t addr : PCF_ADDRS) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() != 0) return false;
    }
    return true;
}

// No retries or automatic restart after losing a required device.
[[noreturn]] static void inhibit() {
    PinConfig::setOutput("RL1", false);
    PinConfig::setOutput("RL2", false);
    cutoff.cancel();
    // Stay inhibited. Do not let watchdog recovery restart into an armed state.
    if (esp_task_wdt_status(nullptr) == ESP_OK) disableLoopWDT();
    for (;;) {
        Serial.println("CarrierBoard V2.4 inhibited. Check N16R2 and 0x20/21/22, then reset.");
        delay(3000);
    }
}
#endif

void setup() {
#ifdef CARRIER24
    // W11 is a spare pair only. Do not expose it as another turnout.
    for (int pin : {14, 21}) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }
#endif
    Serial.begin(115200);
#ifdef CARRIER24
    Serial.setTxTimeoutMs(0);
#else
    // Reject the legacy automatic route on modules with a different flash size.
    if (ESP.getFlashChipSize() != 8u * 1024 * 1024) {
        for (;;) { Serial.println("V2.3 only. Verify module size."); delay(2000); }
    }
    delay(2500);  // legacy serial startup
#endif

    Serial.println(F("\n\n=================================================="));
    Serial.println(F(" === SYSTEM START ==="));
#ifdef CARRIER24
    Serial.printf("CarrierBoard V2.4  flash=%u PSRAM=%u bytes\n",
                  ESP.getFlashChipSize(), ESP.getPsramSize());
#else
    Serial.println(F(" Stellwerk V2.3 — standalone firmware (ESP32-S3)"));
#endif
    Serial.println(F("=================================================="));
    Serial.printf(" free heap: %u B, sketch: %u B\n",
                  ESP.getFreeHeap(), ESP.getSketchSize());

    String err;
    if (!PinConfig::loadFromBundledDefault(&err)) {
        Serial.println(err);
        for (;;) delay(1000);
    }
    // Keep relay and turnout pins inactive until a fresh key press.
    Serial.println(F("1. Initialisiere Pins"));
    PinConfig::initializePins();
    buttonHandler.begin();  // attach Bounce2 — must happen after pinMode is safe

    // Step 2 — I2C.
    Serial.println(F("2. Starte I2C (IO8/IO9)"));
#ifdef CARRIER24
    if (ESP.getFlashChipSize() != 16u * 1024 * 1024 ||
        !psramFound() || ESP.getPsramSize() == 0 ||
        !Wire.begin(PIN_SDA, PIN_SCL, 100000)) inhibit();
#else
    Wire.begin(PIN_SDA, PIN_SCL, 400000);
#endif
    // 10 ms Bus-Timeout: ein stuck-SDA (z.B. PCF hängt im NACK-State)
    // würde sonst Wire.requestFrom() unbegrenzt blockieren und damit
    // den loop() — Weichen-Pulse würden nicht mehr abgeschaltet.
    Wire.setTimeOut(10);
#ifdef CARRIER24
    if (!busPresent()) inhibit();
#else
    scanI2C();
#endif

    // Release expander pins. The RGB chain exists on V2.3 only.
    Serial.println(F("3. Initialisiere Expander"));
    PinConfig::initializeExpanders();
#ifndef CARRIER24
    wsBootSweep();

    // Step 4 — LED test sequence.
    Serial.println(F("4. Starte LED-Sequenz"));
    startupManager.startSequence();
    stateManager.setState(SystemState::STATE_C);
    lastButtonPress = "T_C";  // synthetic — boot sequence

#else
    if (!cutoff.begin()) inhibit();
    enableLoopWDT();
    if (esp_task_wdt_status(nullptr) != ESP_OK) inhibit();
    Serial.println("Release all mode keys. Waiting for a new press.");
#endif
    Serial.println(F("=== SYSTEM BEREIT ==="));
}

void loop() {
    weichensteuerung.update();
#ifdef CARRIER24
    static uint32_t checked = 0;
    uint32_t nowMs = millis();
    if (uint32_t(nowMs - checked) >= 250) {
        checked = nowMs;
        if (!busPresent()) inhibit();
    }
    SystemState newState = buttonHandler.handleMainButtons();
    const unsigned held = buttonHandler.pressedModeKeys();
    if (routes.accept(nowMs, held == 0, held == 1 && newState != SystemState::STATE_UNKNOWN)) {
        if (!busPresent() || !cutoff.arm()) inhibit();
#else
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
#endif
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
