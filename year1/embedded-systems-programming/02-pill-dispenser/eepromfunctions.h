#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "eeprom_helpers.h"
#include "motorfunctions.h"
#include "types.h"

bool was_turning_on_shutdown(motor_active_state *ms);
bool handle_interrupted_turn(motor_active_state *ms, slot_steps_state *ss, wheel_position_state *ws, trigger_steps_state *ts);
bool was_dispensing_on_shutdown(slot_steps_state *ss, wheel_position_state *ws);

void update_eeprom_slot_steps(slot_steps_state *ss, uint16_t steps);
void update_eeprom_wheel_position(wheel_position_state *ws, uint8_t turns);
void update_eeprom_motor_active(motor_active_state *ms, bool active);
void update_eeprom_trigger_steps(trigger_steps_state *ts, uint16_t steps);
device_state read_eeprom_device_state(device_state_state *ds);
void update_eeprom_device_state(device_state_state *ds, device_state state);
