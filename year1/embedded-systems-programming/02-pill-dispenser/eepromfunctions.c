#include "eepromfunctions.h"

bool was_turning_on_shutdown(motor_active_state *ms) {
    if (eeprom_load_motor_active(ms) && ms->value == 0xAA) {
        return true;
    }
    return false;
}

bool handle_interrupted_turn(motor_active_state *ms, slot_steps_state *ss, wheel_position_state *ws, trigger_steps_state *ts) {
    if (!eeprom_load_slot_steps(ss)) {
        return false;
    }

    if (!eeprom_load_wheel_position(ws)) {
        return false;
    }

    if (!eeprom_load_trigger_steps(ts)) {
        return false;
    }

    if (!recalibrate(ws, ss, ts)) {
        return false;
    }

    update_eeprom_motor_active(ms, false);
    return true;
}

bool was_dispensing_on_shutdown(slot_steps_state *ss, wheel_position_state *ws) {
    bool has_steps = eeprom_load_slot_steps(ss);
    bool has_wheel = eeprom_load_wheel_position(ws);
    return has_steps && has_wheel && ws->value < 7;
}

void update_eeprom_slot_steps(slot_steps_state *ss, uint16_t steps) {
    set_slot_steps_state(ss, steps);
    if (!eeprom_save_slot_steps(ss)) {
        printf("Failed to save slot steps!\n");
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

void update_eeprom_trigger_steps(trigger_steps_state *ts, uint16_t steps) {
    set_trigger_steps_state(ts, steps);

    if (!eeprom_save_trigger_steps(ts)) {
        printf("Failed to save trigger steps!\n");
    }
}

device_state read_eeprom_device_state(device_state_state *ds) {
    if (!eeprom_load_device_state(ds)) {
        printf("Device state invalid or missing, defaulting to CALIBRATING\n");
        update_eeprom_device_state(ds, CALIBRATING);
        return CALIBRATING;
    }

    return (device_state)ds->value;
}

void update_eeprom_device_state(device_state_state *ds, device_state state) {
    set_device_state_state(ds, state);

    if (!eeprom_save_device_state(ds)) {
        printf("Failed to save device state!\n");
    }
}
