#pragma once
#include <stdint.h>

typedef enum {
    CALIBRATING = 0,
    WAITING_TO_DISPENSE = 1,
    DISPENSING = 2
} device_state;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} eeprom_byte;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} motor_active_state;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} wheel_position_state;

typedef struct {
    uint16_t value;
    uint16_t not_value;
} slot_steps_state;

typedef struct {
    uint16_t value;
    uint16_t not_value;
} trigger_steps_state;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} device_state_state;
