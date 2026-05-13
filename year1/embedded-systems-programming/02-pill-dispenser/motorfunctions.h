#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "config.h"

uint16_t calibrate(void);
void dispense_pill(uint16_t slot_steps);
bool recalibrate(void);
