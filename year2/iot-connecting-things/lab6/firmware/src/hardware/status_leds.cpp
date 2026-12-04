#include "status_leds.h"

#include <initializer_list>
#include <hardware/gpio.h>
#include "../board_pins.h"

StatusLeds::StatusLeds() {
    for (int pin : {board::led_low, board::led_normal, board::led_high}) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
        gpio_put(pin, false);
    }
}

void StatusLeds::show(alarm_logic::Status status) {
    gpio_put(board::led_low, status == alarm_logic::Status::Low);
    gpio_put(board::led_normal, status == alarm_logic::Status::Normal);
    gpio_put(board::led_high, status == alarm_logic::Status::High);
}
