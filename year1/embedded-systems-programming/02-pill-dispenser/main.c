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
    motor_active_state ms = { 0x00, 0xFF };
    device_state_state ds = { 0, 0xFF };

    device_state state = read_eeprom_device_state(&ds);


    if (state == CALIBRATING) {
        lora_msg("Device was powered off during calibration, recalibrating...");
        update_eeprom_motor_active(&ms, false);
    } else if (was_turning_on_shutdown(&ms)) {
        lora_msg("Device was turned off mid motor turn, resuming...");
        if (!handle_interrupted_turn(&ms, &ss, &ws, &ts)) {
            lora_msg("Failed to resume interrupted turn, please recalibrate");
            set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
        }
    }

    if (state != WAITING_TO_CALIBRATE && state != CALIBRATING) {
        if (!eeprom_load_slot_steps(&ss) ||
            !eeprom_load_trigger_steps(&ts) ||
            !eeprom_load_wheel_position(&ws)) {

            // EEPROM data is missing or corrupt, force recalibration
            set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
        }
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

                set_device_state(&ds, &state, DISPENSING);
                break;
            }

            case DISPENSING: {
                lora_msg("Starting dispensing");

                for (uint8_t i = ws.value; i < 7; i++) {
                    char msg[] = "Dispensing pill from slot 1";
                    msg[sizeof(msg) - 2] = '1' + i;
                    lora_msg(msg);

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

                    if (i < 6) {
                        sleep_ms(5 * 1000);
                    }
                }

                lora_msg("All pills dispensed, waiting for refill");
                set_device_state(&ds, &state, WAITING_TO_CALIBRATE);
                break;
            }
        }
    }

    return 0;
}
