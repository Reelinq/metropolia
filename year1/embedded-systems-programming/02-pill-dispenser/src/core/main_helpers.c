#include "main_helpers.h"

void set_device_state(device_context *ctx, device_state new_state) {
    update_eeprom_device_state(ctx->ds, new_state);
    *ctx->state = new_state;
}

void lora_send_and_print(const char *msg) {
    lora_msg((char *)msg);
    printf("%s\n", msg);
}

device_state read_eeprom_device_state(device_state_state *ds) {
    if (!eeprom_load_device_state(ds)) {
        lora_send_and_print("Device state invalid or missing, defaulting to CALIBRATING");
        update_eeprom_device_state(ds, CALIBRATING);
        return CALIBRATING;
    }
    return (device_state)ds->value;
}

void validate_eeprom_data(device_context *ctx) {
    if (*ctx->state == WAITING_TO_CALIBRATE || *ctx->state == CALIBRATING) {
        return;
    }

    if (!eeprom_load_slot_steps(ctx->ss) ||
        !eeprom_load_trigger_steps(ctx->ts) ||
        !eeprom_load_wheel_position(ctx->ws)) {
        lora_send_and_print("EEPROM data missing or corrupt, forcing recalibration");
        set_device_state(ctx, WAITING_TO_CALIBRATE);
    }
}

void handle_power_loss_recovery(device_context *ctx) {
    if (*ctx->state == CALIBRATING) {
        lora_send_and_print("Device was powered off during calibration, recalibrating automatically...");
    } else if (*ctx->state == DISPENSING_ROTATING) {
        lora_send_and_print("Device was powered off during rotation, resuming...");
        if (!recalibrate(ctx->ws, ctx->ss, ctx->ts)) {
            lora_send_and_print("Failed to resume interrupted rotation, please recalibrate manually");
            set_device_state(ctx, WAITING_TO_CALIBRATE);
        } else {
            set_device_state(ctx, DISPENSING_ROTATING);
        }
    } else if (*ctx->state == DISPENSING_WAITING) {
        lora_send_and_print("Device was powered off during dispensing timer...");
        set_device_state(ctx, DISPENSING_WAITING);
    } else if (*ctx->state == DISPENSING_PIEZO_CHECK) {
        lora_send_and_print("Device was powered off during dispensing, checking if pill was dispensed...");
        set_device_state(ctx, DISPENSING_PIEZO_CHECK);
    }
}

bool run_calibration(device_context *ctx) {
    calibration_result cr = calibrate();
    if (!cr.success) return false;

    update_eeprom_slot_steps(ctx->ss, cr.steps_per_slot);
    update_eeprom_trigger_steps(ctx->ts, cr.steps_per_trigger);
    update_eeprom_wheel_position(ctx->ws, 0);
    return true;
}

void log_dispensing_slot(device_context *ctx) {
    char msg[32];
    snprintf(msg, sizeof(msg), "Dispensing pill from slot %d", ctx->ws->value + 1);
    lora_send_and_print(msg);
}

void rotate_to_next_slot(device_context *ctx) {
    piezo_flush();
    dispense_pill(ctx->ss->value);
    update_eeprom_wheel_position(ctx->ws, ctx->ws->value + 1);
}

void finish_dispensing(device_context *ctx) {
    lora_send_and_print("All pills dispensed, waiting for refill");
    update_eeprom_wheel_position(ctx->ws, 0);
    set_device_state(ctx, WAITING_TO_CALIBRATE);
}
