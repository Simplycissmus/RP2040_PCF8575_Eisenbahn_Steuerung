#pragma once
#ifdef CARRIER24
#include <Arduino.h>
#include <driver/gpio.h>
#include <esp_timer.h>

// One window for all seven turnouts. The timer runs in the ESP timer task,
// independent of the Arduino loop. This cannot replace a driver-side one-shot.
class PulseCutoff {
    portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
    esp_timer_handle_t timer = nullptr;
    uint32_t active = 0;  // V2.4 turnout GPIOs are all below 32.
    bool open = false;
    static void expire(void *self) {
        static_cast<PulseCutoff *>(self)->cancel();
    }
public:
    bool begin() {
        esp_timer_create_args_t args = {};
        args.callback = expire;
        args.arg = this;
        args.name = "turnouts";
        return esp_timer_create(&args, &timer) == ESP_OK;
    }
    bool arm() {
        portENTER_CRITICAL(&lock);
        const bool idle = !open;
        if (idle) open = true;
        portEXIT_CRITICAL(&lock);
        if (idle && esp_timer_start_once(timer, 1000000) == ESP_OK) return true;
        cancel();
        return false;
    }
    void write(uint8_t gpio, bool high) {
        if (gpio >= 32) return;
        portENTER_CRITICAL(&lock);
        const uint32_t bit = uint32_t(1) << gpio;
        if (high && open) active |= bit;
        else active &= ~bit;
        gpio_set_level(gpio_num_t(gpio), high && open);
        portEXIT_CRITICAL(&lock);
    }
    void cancel() {
        portENTER_CRITICAL(&lock);
        open = false;
        while (active) {
            gpio_set_level(gpio_num_t(__builtin_ctz(active)), 0);
            active &= active - 1;
        }
        portEXIT_CRITICAL(&lock);
    }
};
extern PulseCutoff cutoff;
#endif
