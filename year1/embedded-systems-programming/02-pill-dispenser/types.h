#pragma once
#include <stdint.h>

typedef enum {
    WAITING_TO_CALIBRATE = 0,
    CALIBRATING = 1,
    WAITING_TO_DISPENSE = 2,
    DISPENSING_ROTATING = 3,
    DISPENSING_WAITING = 4
} device_state;

typedef struct {
    uint8_t value;
    uint8_t not_value;
} eeprom_byte;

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
