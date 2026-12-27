#pragma once
struct esp_timer_create_args_t {
    void (*callback)(void*);
    void *arg;
    const char* name;
};
using esp_timer_handle_t = esp_timer_create_args_t*;
inline esp_timer_create_args_t clockEvent;
constexpr int ESP_OK = 0;
inline bool failStart = false;
inline int esp_timer_create(esp_timer_create_args_t* args, esp_timer_handle_t* timer) {
    clockEvent = *args;
    *timer = &clockEvent;
    return ESP_OK;
}
inline int esp_timer_start_once(esp_timer_handle_t timer, uint64_t us) {
    assert(timer == &clockEvent && us == 1000000);
    return failStart ? -1 : ESP_OK;
}
