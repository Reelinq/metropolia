#include "eeprom_helpers.h"

// --- EEPROM low level read/write functions ---

static void mem_addr_to_bytes(uint16_t mem_addr, uint8_t *buf) {
    buf[0] = (uint8_t)(mem_addr >> 8);// High byte of address
    buf[1] = (uint8_t)(mem_addr & 0xFF); // Low byte of address
}

static bool eeprom_write(uint16_t mem_addr, const uint8_t *data, size_t len) {
    uint8_t buf[2 + len];
    mem_addr_to_bytes(mem_addr, buf);
    for (size_t i = 0; i < len; i++) buf[2 + i] = data[i];

    int bytes_written = i2c_write_blocking(I2C_PORT, EEPROM_ADDR, buf, 2 + len, false);
    if (bytes_written < 0) return false;

    sleep_ms(5); // Wait 5ms for EEPROM to finish internal write

    return true;
}

static bool eeprom_read(uint16_t mem_addr, uint8_t *data, size_t len) {
    uint8_t addr_buf[2];
    mem_addr_to_bytes(mem_addr, addr_buf);

    if (i2c_write_blocking(I2C_PORT, EEPROM_ADDR, addr_buf, 2, true) < 0) // Set the internal address pointer
        return false;
    if (i2c_read_blocking(I2C_PORT, EEPROM_ADDR, data, len, false) < 0) // Read data into buffer
        return false;
    return true;
}

// --- Higher level helper functions for saving/loading structured data ---

static bool save_eeprom_byte(uint16_t addr, eeprom_byte *eb) {
    uint8_t buf[2] = { eb->value, eb->not_value };
    if (!eeprom_write(addr, buf, 2)) {
        printf("EEPROM write failed at addr 0x%04X!\n", addr);
        return false;
    }
    return true;
}

static bool load_eeprom_byte(uint16_t addr, eeprom_byte *eb) {
    uint8_t buf[2];
    if (!eeprom_read(addr, buf, 2)) {
        printf("EEPROM read failed at addr 0x%04X!\n", addr);
        return false;
    }
    if (buf[0] != (uint8_t)~buf[1]) {
        printf("EEPROM data corrupt at addr 0x%04X!\n", addr);
        return false;
    }
    eb->value = buf[0];
    eb->not_value = buf[1];
    return true;
}

static bool save_eeprom_u16pair(uint16_t addr, uint16_t value, uint16_t not_value) {
    uint8_t buf[4] = {
        (uint8_t)(value >> 8), (uint8_t)(value & 0xFF),
        (uint8_t)(not_value >> 8), (uint8_t)(not_value & 0xFF)
    };
    if (!eeprom_write(addr, buf, 4)) {
        printf("EEPROM write failed at addr 0x%04X!\n", addr);
        return false;
    }
    return true;
}

static bool load_eeprom_u16pair(uint16_t addr, uint16_t *value, uint16_t *not_value) {
    uint8_t buf[4];
    if (!eeprom_read(addr, buf, 4)) {
        printf("EEPROM read failed at addr 0x%04X!\n", addr);
        return false;
    }
    *value = (uint16_t)(buf[0] << 8) | buf[1];
    *not_value = (uint16_t)(buf[2] << 8) | buf[3];
    if (*value != (uint16_t)~(*not_value)) {
        printf("EEPROM data corrupt at addr 0x%04X!\n", addr);
        return false;
    }
    return true;
}

// --- Higher level functions for motor ---

static bool is_motor_active_state_valid(const motor_active_state *ms) {
    return (ms->value == 0xAA || ms->value == 0x00) &&
           (ms->value == (uint8_t)~ms->not_value);
}

void set_motor_active_state(motor_active_state *ms, bool active) {
    ms->value = active ? 0xAA : 0x00;
    ms->not_value = ~ms->value;
}

bool eeprom_save_motor_active(const motor_active_state *ms) {
    eeprom_byte eb = { ms->value, ms->not_value };
    if (!save_eeprom_byte(MOTOR_ACTIVE_ADDR, &eb)) {
        return false;
    }
    printf("Saved motor_active=0x%02X at addr 0x%04X\n", ms->value, MOTOR_ACTIVE_ADDR);
    return true;
}

bool eeprom_load_motor_active(motor_active_state *ms) {
    eeprom_byte eb;
    if (!load_eeprom_byte(MOTOR_ACTIVE_ADDR, &eb)) {
        return false;
    }
    ms->value = eb.value;
    ms->not_value = eb.not_value;
    if (!is_motor_active_state_valid(ms)) {
        printf("EEPROM motor_active unexpected value (0x%02X)!\n", ms->value);
        return false;
    }
    printf("Read motor_active=0x%02X from addr 0x%04X\n", ms->value, MOTOR_ACTIVE_ADDR);
    return true;
}

// --- Higher level functions for wheel position ---

static bool is_wheel_position_state_valid(const wheel_position_state *ws) {
    return (ws->value <= 7) &&
           (ws->value == (uint8_t)~ws->not_value);
}

void set_wheel_position_state(wheel_position_state *ws, uint8_t turns) {
    ws->value = turns;
    ws->not_value = ~turns;
}

bool eeprom_save_wheel_position(const wheel_position_state *ws) {
    eeprom_byte eb = { ws->value, ws->not_value };
    if (!save_eeprom_byte(WHEEL_POS_ADDR, &eb)) {
        return false;
    }
    printf("Saved wheel_position=%u at addr 0x%04X\n", ws->value, WHEEL_POS_ADDR);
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

// --- Higher level functions for slot steps ---

static bool is_slot_steps_valid(const slot_steps_state *ss) {
    return (ss->value >= MIN_SLOT_STEPS) &&
           (ss->value <= MAX_SLOT_STEPS) &&
           (ss->value == (uint16_t)~ss->not_value);
}

void set_slot_steps_state(slot_steps_state *ss, uint16_t steps) {
    ss->value = steps;
    ss->not_value = ~steps;
}

bool eeprom_save_slot_steps(const slot_steps_state *ss) {
    if (!save_eeprom_u16pair(SLOT_STEPS_ADDR, ss->value, ss->not_value)) {
        return false;
    }
    printf("Saved slot_steps=%u at addr 0x%04X\n", ss->value, SLOT_STEPS_ADDR);
    return true;
}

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

// --- Higher level functions for trigger steps ---

static bool is_trigger_steps_valid(const trigger_steps_state *ts) {
    return (ts->value >= MIN_TRIGGER_STEPS) &&
           (ts->value <= MAX_TRIGGER_STEPS_VALID) &&
           (ts->value == (uint16_t)~ts->not_value);
}

void set_trigger_steps_state(trigger_steps_state *ts, uint16_t steps) {
    ts->value = steps;
    ts->not_value = ~steps;
}

bool eeprom_save_trigger_steps(const trigger_steps_state *ts) {
    if (!save_eeprom_u16pair(TRIGGER_STEPS_ADDR, ts->value, ts->not_value)) {
        return false;
    }

    printf("Saved trigger_steps=%u at addr 0x%04X\n", ts->value, TRIGGER_STEPS_ADDR);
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
            MAX_TRIGGER_STEPS_VALID
        );
        return false;
    }

    printf("Read trigger_steps=%u from addr 0x%04X\n", ts->value, TRIGGER_STEPS_ADDR);
    return true;
}

// --- Higher level functions for device state ---

static bool is_device_state_valid(const device_state_state *ds) {
    return (ds->value <= DEVICE_STATES_AMOUNT - 1) &&
           (ds->value == (uint8_t)~ds->not_value);
}

void set_device_state_state(device_state_state *ds, device_state state) {
    ds->value = (uint8_t)state;
    ds->not_value = ~ds->value;
}

bool eeprom_save_device_state(const device_state_state *ds) {
    eeprom_byte eb = { ds->value, ds->not_value };

    if (!save_eeprom_byte(DEVICE_STATE_ADDR, &eb)) {
        return false;
    }

    printf("Saved device_state=%u at addr 0x%04X\n", ds->value, DEVICE_STATE_ADDR);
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
        printf("EEPROM device_state out of range (%u)! Expected 0-%u\n", ds->value, DEVICE_STATES_AMOUNT - 1);
        return false;
    }

    printf("Read device_state=%u from addr 0x%04X\n", ds->value, DEVICE_STATE_ADDR);
    return true;
}
