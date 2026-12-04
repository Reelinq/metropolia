#include "button.h"

Button::Button(uint pin) : pin_(pin) {
    gpio_init(pin_);
    gpio_set_dir(pin_, GPIO_IN);
    gpio_pull_up(pin_);
}

bool Button::justPressed() {
    const bool raw = !gpio_get(pin_); // true if pressed
    const absolute_time_t now = get_absolute_time();
    if (raw != lastRaw_) {
        lastRaw_ = raw;
        changedAt_ = now;
        return false;
    }
    if (raw != stable_ && absolute_time_diff_us(changedAt_, now) >= debounceUs) {
        stable_ = raw;
        return raw;
    }
    return false;
}
