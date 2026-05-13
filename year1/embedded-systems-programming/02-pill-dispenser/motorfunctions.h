#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "config.h"
#include "eeprom_helpers.h"
#include "types.h"

typedef struct {
    uint16_t steps_per_slot;
    uint16_t steps_per_trigger;
    bool success;
} calibration_result;

calibration_result calibrate(void);
void dispense_pill(uint16_t slot_steps);
bool recalibrate(wheel_position_state *ws, slot_steps_state *ss, trigger_steps_state *ts);
