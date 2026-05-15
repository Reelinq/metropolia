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

    lora_send_and_print("Boot");
    sleep_ms(1000); // Give LoRa module time to send message

    while (true) {
        switch (state) {
            case WAITING_TO_CALIBRATE: {
                printf("Waiting to calibrate\n");
                wait_for_button(LED_WAIT_BLINK, PIN_SW0);
                set_device_state(&ctx, CALIBRATING);
                break;
            }

            case CALIBRATING: {
                char msg[64];
                snprintf(msg, sizeof(msg), "Calibrating %d times...\n", CALIB_ROTATIONS);
                lora_send_and_print(msg);
                bool success = run_calibration(&ctx);
                lora_send_and_print(success ? "Calibration successful" : "Calibration failed");
                set_device_state(&ctx, success ? WAITING_TO_DISPENSE : WAITING_TO_CALIBRATE);
                break;
            }

            case WAITING_TO_DISPENSE: {
                lora_send_and_print("Waiting to dispense");
                wait_for_button(LED_WAIT_ON, PIN_SW1);
                set_device_state(&ctx, DISPENSING_ROTATING);
                break;
            }

            case DISPENSING_ROTATING: {
                if (ws.value >= 7) {
                    finish_dispensing(&ctx);
                } else {
                    rotate_to_next_slot(&ctx);
                    set_device_state(&ctx, DISPENSING_PIEZO_CHECK);
                }
                break;
            }

            case DISPENSING_PIEZO_CHECK: {
                sleep_ms(FALLTIME);
                bool dispensed = piezo_detected() != 0;

                char error_msg[64];
                char msg[64];

                snprintf(error_msg, sizeof(error_msg),
                        "Pill not dispensed from slot %d", (int)ws.value + 1);

                snprintf(msg, sizeof(msg),
                        "Pill dispensed from slot %d", (int)ws.value + 1);

                lora_send_and_print(dispensed ? msg : error_msg);
                if (!dispensed) { led_blink(5); }
                set_device_state(&ctx, DISPENSING_WAITING);
                break;
            }

            case DISPENSING_WAITING: {
                sleep_ms(SECONDS_BETWEEN_PILLS * 1000);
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
