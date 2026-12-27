#pragma once
#include <stdint.h>

// V2.4 only. Require all keys up after startup and after each request.
// An event during a pulse is discarded, never queued or used to extend it.
class RouteGate {
    bool armed = false;
    bool busy = false;
    uint32_t last = 0;
public:
    bool accept(uint32_t now, bool released, bool singlePress) {
        if (busy && uint32_t(now - last) >= 1250) busy = false;
        if (released) {
            armed = !busy;
            return false;
        }
        const bool allow = armed && !busy && singlePress;
        armed = false;
        if (allow) {
            busy = true;
            last = now;
        }
        return allow;
    }
};
