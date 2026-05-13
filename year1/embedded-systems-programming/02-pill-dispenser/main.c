#include "pico/stdlib.h"
#include "config.h"
#include "init.h"
#include "motorfunctions.h"
#include "ledfunctions.h"
#include "buttonfunctions.h"
#include "piezofunctions.h"
#include "eepromfunctions.h"

typedef enum {
    CALIBRATING,
    DISPENSING
} device_state;

int main(void) {
    init_everything();

    slot_steps_state ss = { 0, 0xFFFF };
    trigger_steps_state ts = { 0, 0xFFFF };
    wheel_position_state ws = { 0, 0xFF };
    motor_active_state ms = { 0x00, 0xFF };

    if (was_turning_on_shutdown(&ms)) { // BUG: code stuck in this function, does not progress further
        if (!handle_interrupted_turn(&ms, &ss, &ws, &ts)) return 1;
    }

    // If was turning on shutdown, it was also dispensing, so this check is sufficient to determine state
    device_state state = was_dispensing_on_shutdown(&ss, &ws) ? DISPENSING : CALIBRATING;

    while (true) {
        switch (state) {
            case CALIBRATING:
                wait_for_button(LED_WAIT_BLINK, PIN_SW0);
                calibration_result cr = calibrate();
                if (!cr.success) {
                    state = CALIBRATING;
                    break;
                }
                update_eeprom_slot_steps(&ss, cr.steps_per_slot);
                update_eeprom_trigger_steps(&ts, cr.steps_per_trigger);
                update_eeprom_wheel_position(&ws, 0);
                wait_for_button(LED_WAIT_ON, PIN_SW1);
                state = DISPENSING;
                break;

            case DISPENSING:
                for (uint8_t i = ws.value; i < 7; i++) {
                    update_eeprom_motor_active(&ms, true);
                    dispense_pill(ss.value);
                    sleep_ms(FALLTIME);
                    if (piezo_detected() == 0) { led_blink(5); } //BUG: Does not work with first pill for some reason, but should be fine for subsequent ones
                    update_eeprom_wheel_position(&ws, i + 1);
                    update_eeprom_motor_active(&ms, false);
                    if (i < 6) { sleep_ms(5 * 1000); }
                }
                state = CALIBRATING;
                break;
        }
    }

    return 0;
}
