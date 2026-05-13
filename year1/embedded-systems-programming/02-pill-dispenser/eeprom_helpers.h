#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "hardware/i2c.h"
#include "config.h"
#include "eepromfunctions.h"
#include "types.h"

void set_motor_active_state(motor_active_state *ms, bool active);
bool eeprom_save_motor_active(const motor_active_state *ms);
bool eeprom_load_motor_active(motor_active_state *ms);

void set_wheel_position_state(wheel_position_state *ws, uint8_t turns);
bool eeprom_save_wheel_position(const wheel_position_state *ws);
bool eeprom_load_wheel_position(wheel_position_state *ws);

void set_slot_steps_state(slot_steps_state *ss, uint16_t steps);
bool eeprom_save_slot_steps(const slot_steps_state *ss);
bool eeprom_load_slot_steps(slot_steps_state *ss);

void set_trigger_steps_state(trigger_steps_state *ts, uint16_t steps);
bool eeprom_save_trigger_steps(const trigger_steps_state *ts);
bool eeprom_load_trigger_steps(trigger_steps_state *ts);

void set_device_state_state(device_state_state *ds, device_state state);
bool eeprom_save_device_state(const device_state_state *ds);
bool eeprom_load_device_state(device_state_state *ds);
