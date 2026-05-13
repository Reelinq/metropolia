#include "eepromfunctions.h"

bool was_turning_on_shutdown(motor_active_state *ms) {
    if (eeprom_load_motor_active(ms) && ms->value == 0xAA) {
        return true;
    }
    return false;
}

bool handle_interrupted_turn(motor_active_state *ms, calib_step_state *cs) {
    if (!recalibrate()) {
        return false;
    }
    if (!eeprom_load_calib_step(cs)) {
        return false;
    }
    update_eeprom_motor_active(ms, false);
    return true;
}

bool was_dispensing_on_shutdown(calib_step_state *cs, wheel_position_state *ws) {
    bool has_calib = eeprom_load_calib_step(cs);
    bool has_wheel = eeprom_load_wheel_position(ws);
    return has_calib && has_wheel && ws->value < 7;
}

void update_eeprom_calib_step(calib_step_state *cs, uint8_t step) {
    set_calib_step_state(cs, step);
    if (!eeprom_save_calib_step(cs)) {
        printf("Failed to save calibration step!\n");
    }
}

void update_eeprom_wheel_position(wheel_position_state *ws, uint8_t turns) {
    set_wheel_position_state(ws, turns);
    if (!eeprom_save_wheel_position(ws)) {
        printf("Failed to save wheel position!\n");
    }
}

void update_eeprom_motor_active(motor_active_state *ms, bool active) {
    set_motor_active_state(ms, active);
    if (!eeprom_save_motor_active(ms)) {
        printf("Failed to save motor active state!\n");
    }
}
