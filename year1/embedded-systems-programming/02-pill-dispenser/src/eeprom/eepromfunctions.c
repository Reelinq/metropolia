#include "eepromfunctions.h"

// --- Update functions ---

#define UPDATE_EEPROM(set_fn, save_fn, state_ptr, value, label) \
    do { \
        set_fn((state_ptr), (value)); \
        if (!save_fn((state_ptr))) { \
            printf("Failed to save %s!\n", label); \
        } \
    } while (0)

void update_eeprom_slot_steps(slot_steps_state *ss, uint16_t steps) {
    UPDATE_EEPROM(set_slot_steps_state, eeprom_save_slot_steps, ss, steps, "slot steps");
}

void update_eeprom_wheel_position(wheel_position_state *ws, uint8_t turns) {
    UPDATE_EEPROM(set_wheel_position_state, eeprom_save_wheel_position, ws, turns, "wheel position");
}

void update_eeprom_trigger_steps(trigger_steps_state *ts, uint16_t steps) {
    UPDATE_EEPROM(set_trigger_steps_state, eeprom_save_trigger_steps, ts, steps, "trigger steps");
}

void update_eeprom_device_state(device_state_state *ds, device_state state) {
    UPDATE_EEPROM(set_device_state_state, eeprom_save_device_state, ds, state, "device state");
}

// --- Load functions ---

bool eeprom_load_slot_steps(slot_steps_state *ss) {
    if (!load_eeprom_u16pair(SLOT_STEPS_ADDR, &ss->value, &ss->not_value)) {
        printf("Failed to load slot_steps from EEPROM!\n");
        return false;
    }
    if (!is_slot_steps_valid(ss)) {
        printf(
            "EEPROM slot_steps out of range (%u)! Expected %u-%u\n",
            ss->value,
            MIN_SLOT_STEPS,
            MAX_SLOT_STEPS
        );
        return false;
    }
    printf("Read slot_steps=%u from addr 0x%04X\n", ss->value, SLOT_STEPS_ADDR);
    return true;
}

bool eeprom_load_wheel_position(wheel_position_state *ws) {
    eeprom_byte eb;
    if (!load_eeprom_byte(WHEEL_POS_ADDR, &eb)) {
        printf("Failed to load wheel_position from EEPROM!\n");
        return false;
    }
    ws->value = eb.value;
    ws->not_value = eb.not_value;
    if (!is_wheel_position_state_valid(ws)) {
        printf("EEPROM wheel_position out of range (%u)!\n", ws->value);
        return false;
    }
    printf("Read wheel_position=%u from addr 0x%04X\n", ws->value, WHEEL_POS_ADDR);
    return true;
}

bool eeprom_load_trigger_steps(trigger_steps_state *ts) {
    if (!load_eeprom_u16pair(TRIGGER_STEPS_ADDR, &ts->value, &ts->not_value)) {
        printf("Failed to load trigger_steps from EEPROM!\n");
        return false;
    }

    if (!is_trigger_steps_valid(ts)) {
        printf(
            "EEPROM trigger_steps out of range (%u)! Expected %u-%u\n",
            ts->value,
            MIN_TRIGGER_STEPS,
            MAX_TRIGGER_STEPS
        );
        return false;
    }

    printf("Read trigger_steps=%u from addr 0x%04X\n", ts->value, TRIGGER_STEPS_ADDR);
    return true;
}

bool eeprom_load_device_state(device_state_state *ds) {
    eeprom_byte eb;

    if (!load_eeprom_byte(DEVICE_STATE_ADDR, &eb)) {
        printf("Failed to load device_state from EEPROM!\n");
        return false;
    }

    ds->value = eb.value;
    ds->not_value = eb.not_value;

    if (!is_device_state_valid(ds)) {
        printf("EEPROM device_state out of range (%u)! Expected 0-%u\n", ds->value, DEVICE_STATE_COUNT - 1);
        return false;
    }

    printf("Read device_state=%u from addr 0x%04X\n", ds->value, DEVICE_STATE_ADDR);
    return true;
}
