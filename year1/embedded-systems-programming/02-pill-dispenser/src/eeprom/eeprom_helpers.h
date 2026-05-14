#pragma once

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "hardware/i2c.h"
#include "config.h"
#include "types.h"

bool load_eeprom_byte(uint16_t addr, eeprom_byte *eb);
bool load_eeprom_u16pair(uint16_t addr, uint16_t *value, uint16_t *not_value);

bool is_wheel_position_state_valid(const wheel_position_state *ws);
void set_wheel_position_state(wheel_position_state *ws, uint8_t turns);
bool eeprom_save_wheel_position(const wheel_position_state *ws);

bool is_slot_steps_valid(const slot_steps_state *ss);
void set_slot_steps_state(slot_steps_state *ss, uint16_t steps);
bool eeprom_save_slot_steps(const slot_steps_state *ss);

bool is_trigger_steps_valid(const trigger_steps_state *ts);
void set_trigger_steps_state(trigger_steps_state *ts, uint16_t steps);
bool eeprom_save_trigger_steps(const trigger_steps_state *ts);

bool is_device_state_valid(const device_state_state *ds);
void set_device_state_state(device_state_state *ds, device_state state);
bool eeprom_save_device_state(const device_state_state *ds);
