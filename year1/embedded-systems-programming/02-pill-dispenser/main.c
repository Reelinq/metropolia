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

    calib_step_state cs = { 1, 0xFE };
    wheel_position_state ws = { 0, 0xFF };
    motor_active_state ms = { 0x00, 0xFF };

    if (was_turning_on_shutdown(&ms)) {
        if (!handle_interrupted_turn(&ms, &cs)) return 1;
    }

    device_state state = was_dispensing_on_shutdown(&cs, &ws) ? DISPENSING : CALIBRATING;

    while (true) {
        switch (state) {
            case CALIBRATING:
                wait_for_button(LED_WAIT_BLINK, PIN_SW0);
                uint16_t slot_steps = calibrate();
                update_eeprom_calib_step(&cs, step);
                update_eeprom_wheel_position(&ws, 0);
                wait_for_button(LED_WAIT_ON, PIN_SW1);
                state = DISPENSING;
                break;

            case DISPENSING:
                for (uint8_t i = ws.value; i < 7; i++) {
                    update_eeprom_motor_active(&ms, true);
                    dispense_pill(slot_steps);
                    update_eeprom_motor_active(&ms, false);
                    sleep_ms(FALLTIME);
                    if (piezo_detected() == 0) { led_blink(5); } //BUG: Does not work with first pill for some reason, but should be fine for subsequent ones
                    update_eeprom_wheel_position(&ws, i + 1);
                    if (i < 6) { sleep_ms(5 * 1000); }
                }
                state = CALIBRATING;
                break;
        }
    }

    return 0;
}
