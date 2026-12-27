#pragma once
#include <cstdint>
#include <cassert>
// Single-threaded timer simulation.
#define portMUX_TYPE bool
#define portMUX_INITIALIZER_UNLOCKED false
inline void portENTER_CRITICAL(bool* held) { assert(!*held); *held = true; }
inline void portEXIT_CRITICAL(bool* held) { assert(*held); *held = false; }
