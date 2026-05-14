#include "pico/stdlib.h"
#include "config.h"
#include "init.h"
#include "motorfunctions.h"
#include "ledfunctions.h"
#include "buttonfunctions.h"
#include "piezofunctions.h"
#include "eepromfunctions.h"
#include "lorafunctions.h"

int main(void) {
    init_everything();

    slot_steps_state ss = { 0, 0xFFFF };
    trigger_steps_state ts = { 0, 0xFFFF };
    wheel_position_state ws = { 0, 0xFF };
    motor_active_state ms = { 0x00, 0xFF };
    device_state_state ds = { 0, 0xFF }; // calibrating = 0, waiting for dispense = 1, dispensing = 2

    device_state state = read_eeprom_device_state(&ds);

    if (was_turning_on_shutdown(&ms)) {
        lora_msg("Device was turned off mid motor turn, resuming...");
        if (!handle_interrupted_turn(&ms, &ss, &ws, &ts)) {
            lora_msg("Failed to resume interrupted turn, please recalibrate");
            state = CALIBRATING;
        }
    }

    if (state != CALIBRATING) {
        if (!eeprom_load_slot_steps(&ss) ||
        !eeprom_load_trigger_steps(&ts) ||
        !eeprom_load_wheel_position(&ws)) {
            // EEPROM data is missing or corrupt, force recalibration
            state = CALIBRATING;
        }
    }

    lora_msg("Device booted up");

    while (true) {
        switch (state) {
            case CALIBRATING: {
                update_eeprom_device_state(&ds, CALIBRATING);
                lora_msg("Waiting for button press to start calibration");
                wait_for_button(LED_WAIT_BLINK, PIN_SW0);
                calibration_result cr = calibrate();
                if (!cr.success) {
                    state = CALIBRATING;
                    lora_msg("Calibration failed");
                    break;
                }
                lora_msg("Calibration successful");
                update_eeprom_slot_steps(&ss, cr.steps_per_slot);
                update_eeprom_trigger_steps(&ts, cr.steps_per_trigger);
                update_eeprom_wheel_position(&ws, 0);
                update_eeprom_device_state(&ds, WAITING_TO_DISPENSE);
                state = WAITING_TO_DISPENSE;
                break;
            }

            case WAITING_TO_DISPENSE: {
                lora_msg("Waiting for button press to start dispensing");
                wait_for_button(LED_WAIT_ON, PIN_SW1);
                update_eeprom_device_state(&ds, DISPENSING);
                state = DISPENSING;
                break;
            }

            case DISPENSING: {
                lora_msg("Starting dispensing");
                for (uint8_t i = ws.value; i < 7; i++) {
                    lora_msg("Dispensing pill from slot " + (char)(i + '1'));
                    piezo_flush();
                    update_eeprom_motor_active(&ms, true);
                    dispense_pill(ss.value);
                    sleep_ms(FALLTIME);
                    if (piezo_detected() == 0) {
                        lora_msg("Pill not dispensed");
                        led_blink(5);
                    } else {
                        lora_msg("Pill dispensed");
                    }
                    update_eeprom_wheel_position(&ws, i + 1);
                    update_eeprom_motor_active(&ms, false);
                    if (i < 6) { sleep_ms(5 * 1000); }
                }
                lora_msg("All pills dispensed, waiting for refill");
                update_eeprom_device_state(&ds, CALIBRATING);
                state = CALIBRATING;
                break;
            }
        }
    }

    return 0;
}
