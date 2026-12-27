#include "Arduino.h"
#include "Wire.h"

void setup();
void loop();

int main() {
    setup();
    loop();
    assert((Wire.calls == std::vector<int>{0x20, 0x21, 0x22}));
    assert(Serial.text.find("0x20 ACK (0)\n0x21 ACK (0)\n0x22 ACK (0)") != std::string::npos);
    for (int addr : {0x20, 0x21, 0x22}) {
        Serial.text.clear();
        Wire.calls.clear();
        Wire.missing = addr;
        loop();
        assert((Wire.calls == std::vector<int>{0x20, 0x21, 0x22}));
        char error[32];
        std::snprintf(error, sizeof(error), "0x%02X ERROR (2)", unsigned(addr));
        assert(Serial.text.find(error) != std::string::npos);
    }
    Serial.text.clear();
    Wire.calls.clear();
    Wire.available = false;
    setup();
    loop();
    assert(Wire.calls.empty());
    assert(Serial.text.find("init failed") != std::string::npos);
}
