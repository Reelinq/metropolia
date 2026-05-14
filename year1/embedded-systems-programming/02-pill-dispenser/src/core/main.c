#include <stdio.h>
#include "pico/stdlib.h"

#include "init.h"
#include "eepromfunctions.h"
#include "lorafunctions.h"
#include "main_helpers.h"

int main(void) {
    init_everything();

    slot_steps_state ss = { 0, 0xFFFF };
    trigger_steps_state ts = { 0, 0xFFFF };
    wheel_position_state ws = { 0, 0xFF };
    device_state_state ds = { 0, 0xFF };

    device_state state = read_eeprom_device_state(&ds);

    device_context ctx = { &ss, &ts, &ws, &ds, &state };

    validate_eeprom_data(&ctx);
    handle_power_loss_recovery(&ctx);

    lora_send_and_print("Device booted up");

    while (true) {
        switch (state) {
            case WAITING_TO_CALIBRATE: {
                lora_send_and_print("Waiting for button press to start calibration");
                wait_for_button(LED_WAIT_BLINK, PIN_SW0);
                set_device_state(&ctx, CALIBRATING);
                break;
            }

            case CALIBRATING: {
                lora_send_and_print("Starting calibration...");
                bool success = run_calibration(&ctx);
                lora_send_and_print(success ? "Calibration successful" : "Calibration failed");
                set_device_state(&ctx, success ? WAITING_TO_DISPENSE : WAITING_TO_CALIBRATE);
                break;
            }

            case WAITING_TO_DISPENSE: {
                lora_send_and_print("Waiting for button press to start dispensing");
                wait_for_button(LED_WAIT_ON, PIN_SW1);
                set_device_state(&ctx, DISPENSING_ROTATING);
                break;
            }

            case DISPENSING_ROTATING: {
                if (ws.value >= 7) {
                    finish_dispensing(&ctx);
                } else {
                    log_dispensing_slot(&ctx);
                    rotate_to_next_slot(&ctx);
                    set_device_state(&ctx, DISPENSING_PIEZO_CHECK);
                }
                break;
            }

            case DISPENSING_PIEZO_CHECK: {
                sleep_ms(FALLTIME);
                bool dispensed = piezo_detected() != 0;
                lora_send_and_print(dispensed ? "Pill dispensed" : "Pill not dispensed");
                if (!dispensed) { led_blink(5); }
                set_device_state(&ctx, DISPENSING_WAITING);
                break;
            }

            case DISPENSING_WAITING: {
                sleep_ms(5 * 1000);
                if (ws.value >= 7) {
                    finish_dispensing(&ctx);
                } else {
                    set_device_state(&ctx, DISPENSING_ROTATING);
                }
                break;
            }

            default: {
                break;
            }
        }
    }

    return 0;
}
