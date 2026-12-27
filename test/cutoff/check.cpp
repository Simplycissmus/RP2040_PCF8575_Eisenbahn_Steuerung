#include <initializer_list>
#include "PulseCutoff.h"
int main() {
    PulseCutoff guard;
    assert(guard.begin());
    guard.write(1, true);
    assert(!outputs[1]);
    assert(guard.arm());
    for (int pin : {1,3,6,10,15,17,18}) {
        guard.write(pin, true);
        assert(outputs[pin]);
    }
    guard.write(3, false);
    assert(!outputs[3]);
    // No loop() calls between driving high and firing the timer.
    clockEvent.callback(clockEvent.arg);
    for (bool high : outputs) assert(!high);
    guard.write(1, true);
    assert(!outputs[1]);
    assert(guard.arm());
    guard.write(1, true);
    assert(!guard.arm() && !outputs[1]);
    failStart = true;
    assert(!guard.arm());
    guard.write(1,true);
    assert(!outputs[1]);
}
