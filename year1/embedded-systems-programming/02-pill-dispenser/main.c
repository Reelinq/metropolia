#include <stdio.h>

#include "pico/stdlib.h"

#include "config.h"
#include "init.h"
#include "motorfunctions.h"
#include "ledfunctions.h"
#include "buttonfunctions.h"
#include "piezofunctions.h"
#include "eepromfunctions.h"
#include "lorafunctions.h"

static void set_device_state(device_state_state *ds, device_state *state, device_state new_state) {
    update_eeprom_device_state(ds, new_state);
    *state = new_state;
}

int main(void) {
    init_everything();

    slot_steps_state ss = { 0, 0xFFFF };
    trigger_steps_state ts = { 0, 0xFFFF };
    wheel_position_state ws = { 0, 0xFF };
    device_state_state ds = { 0, 0xFF };

    device_state state = read_eeprom_device_state(&ds);

    // If we have a state that requires calibration data, verify it exists
    if (state != WAITING_TO_CALIBRATE && state != CALIBRATING) {
        if (!eeprom_load_slot_steps(&ss) ||
            !eeprom_load_trigger_steps(&ts) ||
            !eeprom_load_wheel_position(&ws)) {
            // EEPROM data is missing or corrupt, force recalibration
            lora_msg("EEPROM data missing or corrupt, forcing recalibration");
            set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
        }
    }

    // Handle states we may have been in when power was lost
    if (state == CALIBRATING) {
        lora_msg("Device was powered off during calibration, recalibrating automatically...");
    } else if (state == DISPENSING_ROTATING) {
        lora_msg("Device was powered off during rotation, resuming...");
        if (!recalibrate(&ws, &ss, &ts)) {
            lora_msg("Failed to resume interrupted rotation, please recalibrate manually");
            set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
        } else {
            set_device_state(&ds, &state, DISPENSING_WAITING);
        }
    } else if (state == DISPENSING_WAITING) {
        lora_msg("Device was powered off during dispensing wait, resuming from next pill...");
        set_device_state(&ds, &state, DISPENSING_ROTATING);
    }

    lora_msg("Device booted up");

    while (true) {
        switch (state) {
            case WAITING_TO_CALIBRATE: {
                lora_msg("Waiting for button press to start calibration");
                wait_for_button(LED_WAIT_BLINK, PIN_SW0);
                set_device_state(&ds, &state, CALIBRATING);
                break;
            }

            case CALIBRATING: {
                lora_msg("Starting calibration...");

                calibration_result cr = calibrate();

                if (!cr.success) {
                    lora_msg("Calibration failed");
                    set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
                    break;
                }

                lora_msg("Calibration successful");

                update_eeprom_slot_steps(&ss, cr.steps_per_slot);
                update_eeprom_trigger_steps(&ts, cr.steps_per_trigger);
                update_eeprom_wheel_position(&ws, 0);

                set_device_state(&ds, &state, WAITING_TO_DISPENSE);
                break;
            }

            case WAITING_TO_DISPENSE: {
                lora_msg("Waiting for button press to start dispensing");
                wait_for_button(LED_WAIT_ON, PIN_SW1);
                set_device_state(&ds, &state, DISPENSING_ROTATING);
                break;
            }

            case DISPENSING_ROTATING: {
                if (ws.value >= 7) {
                    lora_msg("All pills dispensed, waiting for refill");
                    update_eeprom_wheel_position(&ws, 0);
                    set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
                    break;
                }

                char msg[] = "Dispensing pill from slot 1";
                msg[sizeof(msg) - 2] = '1' + ws.value;
                lora_msg(msg);

                // Flush piezo to get rid of false positives
                piezo_flush();

                dispense_pill(ss.value);

                update_eeprom_wheel_position(&ws, ws.value + 1);
                set_device_state(&ds, &state, DISPENSING_WAITING);
                break;
            }

            case DISPENSING_WAITING: {
                sleep_ms(FALLTIME);

                if (piezo_detected() == 0) {
                    lora_msg("Pill not dispensed");
                    led_blink(5);
                } else {
                    lora_msg("Pill dispensed");
                }

                if (ws.value < 7) {
                    sleep_ms(5 * 1000);
                    set_device_state(&ds, &state, DISPENSING_ROTATING);
                } else {
                    lora_msg("All pills dispensed, waiting for refill");
                    update_eeprom_wheel_position(&ws, 0);
                    set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
                }
                break;
            }
        }
    }

    return 0;
}
