#pragma once
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <string>

inline void delay(unsigned ms) { assert(ms == 3000); }

struct SerialLog {
    std::string text;
    void begin(unsigned speed) { assert(speed == 115200); }
    void println(const char *line) { text += std::string(line) + "\n"; }
    void printf(const char *format, unsigned addr, const char *message, unsigned status) {
        char line[100];
        std::snprintf(line, sizeof(line), format, addr, message, status);
        text += line;
    }
};
inline SerialLog Serial;
