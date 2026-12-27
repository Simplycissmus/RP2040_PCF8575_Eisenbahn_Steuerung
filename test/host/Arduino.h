#pragma once
// Minimal host-only stand-ins. Compile the actual controller logic, capture
// logical outputs, replace the hardware clock and silence serial diagnostics.
#include <cstdint>
#include <string>
#include <map>
#define F(x) x
struct String : std::string {
    using std::string::string;
    bool endsWith(std::string s) const { return size() >= s.size() && substr(size()-s.size()) == s; }
    void remove(size_t pos) { erase(pos); }
    String(std::string s) : std::string(s) {}
    String(int n) : std::string(std::to_string(n)) {}
};
struct Logger {
    template<class T> void print(T) {}
    template<class T> void println(T) {}
};
inline Logger Serial;
inline unsigned long tick = 0;
inline unsigned long millis() { return tick; }
#define FW_PINCONFIG_H
struct PinConfig {
    inline static std::map<std::string, bool> pins;
    static void setOutput(const char *name, bool value) { pins[name] = value; }
    static void setLED(const char *name, bool value) { pins[name] = value; }
    static uint16_t getExpanderOutputShadow(uint8_t) {
        uint16_t out = 0xffff;
        for (int i=0; i<11; ++i) if (pins.at("L_"+std::to_string(i+1)+"A")) out &= ~(1u<<i);
        return out;
    }
    static uint16_t readExpander(uint8_t) { return 0xffff; }
};
