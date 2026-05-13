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

// --- Higher level functions for calib step ---

static bool is_calib_step_state_valid(const calib_step_state *cs) {
    return (cs->value >= 1 && cs->value <= 8) &&
           (cs->value == (uint8_t)~cs->not_value);
}

void set_calib_step_state(calib_step_state *cs, uint8_t step) {
    cs->value = step;
    cs->not_value = ~step;
}

bool eeprom_save_calib_step(const calib_step_state *cs) {
    eeprom_byte eb = { cs->value, cs->not_value };
    if (!save_eeprom_byte(CALIB_STEP_ADDR, &eb)) {
        return false;
    }
    printf("Saved calib_step=%u at addr 0x%04X\n", cs->value, CALIB_STEP_ADDR);
    return true;
}

bool eeprom_load_calib_step(calib_step_state *cs) {
    eeprom_byte eb;
    if (!load_eeprom_byte(CALIB_STEP_ADDR, &eb)) {
        printf("Failed to load calib_step from EEPROM!\n");
        return false;
    }
    cs->value = eb.value;
    cs->not_value = eb.not_value;
    if (!is_calib_step_state_valid(cs)) {
        printf("EEPROM calib_step out of range (%u)!\n", cs->value);
        return false;
    }
    printf("Read calib_step=%u from addr 0x%04X\n", cs->value, CALIB_STEP_ADDR);
    return true;
}
