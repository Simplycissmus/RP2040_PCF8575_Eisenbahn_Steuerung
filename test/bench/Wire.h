#pragma once
#include <cassert>
#include <cstdint>
#include <vector>

// No payload writes, no GPIO or driver controls in the bench API.
struct ProbeBus {
    bool available = true;
    int missing = -1;
    int pending = -1;
    std::vector<int> calls;
    bool begin(int sda, int scl, int clock) {
        assert(sda == 8 && scl == 9 && clock == 100000);
        return available;
    }
    void setTimeOut(int ms) { assert(ms == 20); }
    void beginTransmission(uint8_t address) {
        assert(available && pending == -1);
        pending = address;
    }
    uint8_t endTransmission(bool stop) {
        assert(stop && pending != -1);
        calls.push_back(pending);
        pending = -1;
        return calls.back() == missing ? 2 : 0;
    }
};
inline ProbeBus Wire;
