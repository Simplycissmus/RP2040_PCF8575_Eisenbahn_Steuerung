// CarrierBoard V2.4, bare bench only. Leave all desk and driver cables off.
// Reset and boot ROM pin states are outside this program's control.
#include <Arduino.h>
#include <Wire.h>

namespace {
constexpr uint8_t addresses[] = {0x20, 0x21, 0x22};
constexpr uint8_t sda = 8;
constexpr uint8_t scl = 9;
bool ready = false;
}

void setup() {
    Serial.begin(115200);
    ready = Wire.begin(sda, scl, 100000);
    if (ready) Wire.setTimeOut(20);
}

void loop() {
    delay(3000);
    if (!ready) {
        Serial.println("V2.4 bench - I2C init failed");
        return;
    }

#ifdef ARDUINO_ARCH_ESP32
    Serial.printf("flash=%u PSRAM=%u bytes\n", ESP.getFlashChipSize(), ESP.getPsramSize());
#endif
    Serial.println("V2.4 bench - address check only at 100 kHz");
    for (uint8_t address : addresses) {
        Wire.beginTransmission(address);
        // STOP after the address. Send no data to the PCF8575 output latches.
        uint8_t status = Wire.endTransmission(true);
        Serial.printf("0x%02X %s (%u)\n", unsigned(address),
                      status == 0 ? "ACK" : "ERROR", unsigned(status));
    }
}
