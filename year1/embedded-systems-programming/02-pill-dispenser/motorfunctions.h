#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "pico/util/queue.h"
#include "config.h"

void opto_gpio_callback(uint gpio, uint32_t event_mask);
uint16_t calibrate(int *step, int calib_rotations, int *slot_steps);
int dispense_pill(uint amount, int step, int slot_steps, int steps_per_revolution);
