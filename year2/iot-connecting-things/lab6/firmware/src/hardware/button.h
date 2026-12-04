#pragma once

#include <pico/stdlib.h>

// Active-low push button with a pull-up and a 25 ms debounce.
class Button {
public:
    explicit Button(uint pin);

    // Poll once per loop pass. Returns true exactly once per debounced press.
    bool justPressed();

private:
    static constexpr int64_t debounceUs = 25000;

    uint pin_;
    bool stable_ = false;
    bool lastRaw_ = false;
    absolute_time_t changedAt_ = get_absolute_time();
};
