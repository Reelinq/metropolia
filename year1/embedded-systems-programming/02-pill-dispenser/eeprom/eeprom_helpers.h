#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "hardware/i2c.h"
#include "config.h"

typedef struct {
    uint8_t value;
    uint8_t not_value;
} eeprom_byte;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} motor_active_state;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} wheel_position_state;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} calib_step_state;

void set_motor_active_state(motor_active_state *ms, bool active);
bool eeprom_save_motor_active(const motor_active_state *ms);
bool eeprom_load_motor_active(motor_active_state *ms);

void set_wheel_position_state(wheel_position_state *ws, uint8_t turns);
bool eeprom_save_wheel_position(const wheel_position_state *ws);
bool eeprom_load_wheel_position(wheel_position_state *ws);

void set_calib_step_state(calib_step_state *cs, uint8_t step);
bool eeprom_save_calib_step(const calib_step_state *cs);
bool eeprom_load_calib_step(calib_step_state *cs);
