#pragma once

#include <stdint.h>
#include "pico/stdlib.h"
#include "config.h"
#include "ledfunctions.h"

typedef enum {
    LED_WAIT_BLINK,
    LED_WAIT_ON
} wait_led_mode;

void wait_for_button(wait_led_mode mode, int sw_pin);
