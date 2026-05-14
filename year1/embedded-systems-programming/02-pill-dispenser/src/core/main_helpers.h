#pragma once

#include <stdio.h>
#include <stdbool.h>
#include "types.h"
#include "motorfunctions.h"
#include "ledfunctions.h"
#include "buttonfunctions.h"
#include "piezofunctions.h"
#include "eepromfunctions.h"
#include "lorafunctions.h"
#include "config.h"


typedef struct {
    slot_steps_state *ss;
    trigger_steps_state *ts;
    wheel_position_state *ws;
    device_state_state *ds;
    device_state *state;
} device_context;

void set_device_state(device_context *ctx, device_state new_state);

void lora_send_and_print(const char *msg);

device_state read_eeprom_device_state(device_state_state *ds);

void validate_eeprom_data(device_context *ctx);
void handle_power_loss_recovery(device_context *ctx);

bool run_calibration(device_context *ctx);
void log_dispensing_slot(device_context *ctx);
void rotate_to_next_slot(device_context *ctx);
void finish_dispensing(device_context *ctx);
