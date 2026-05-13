#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "eeprom_helpers.h"
#include "motorfunctions.h"

bool was_turning_on_shutdown(motor_active_state *ms);
bool handle_interrupted_turn(motor_active_state *ms, calib_step_state *cs);
bool was_dispensing_on_shutdown(calib_step_state *cs, wheel_position_state *ws);
void update_eeprom_calib_step(calib_step_state *cs, uint8_t step);
void update_eeprom_wheel_position(wheel_position_state *ws, uint8_t turns);
void update_eeprom_motor_active(motor_active_state *ms, bool active);
