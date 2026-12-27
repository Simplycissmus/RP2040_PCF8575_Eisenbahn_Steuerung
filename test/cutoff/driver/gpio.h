#pragma once
using gpio_num_t = int;
inline bool outputs[32];
inline void gpio_set_level(int n, bool high) {
    assert(n >= 0 && n < 32);
    outputs[n] = high;
}
