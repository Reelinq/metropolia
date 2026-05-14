#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "eeprom_helpers.h"
#include "motorfunctions.h"
#include "types.h"

void update_eeprom_slot_steps(slot_steps_state *ss, uint16_t steps);
void update_eeprom_wheel_position(wheel_position_state *ws, uint8_t turns);
void update_eeprom_trigger_steps(trigger_steps_state *ts, uint16_t steps);
void update_eeprom_device_state(device_state_state *ds, device_state state);

bool eeprom_load_slot_steps(slot_steps_state *ss);
bool eeprom_load_wheel_position(wheel_position_state *ws);
bool eeprom_load_trigger_steps(trigger_steps_state *ts);
bool eeprom_load_device_state(device_state_state *ds);
