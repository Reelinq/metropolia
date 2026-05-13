#include "pico/stdlib.h"
#include "config.h"
#include "init.h"
#include "motorfunctions.h"
#include "ledfunctions.h"
#include "buttonfunctions.h"
#include "piezofunctions.h"

int main(void) {
    init_everything();

    while (true) {
        wait_for_button(LED_WAIT_BLINK, PIN_SW0);
        uint16_t slot_steps = calibrate();
        int yeet = 0;
        wait_for_button(LED_WAIT_ON, PIN_SW1);
        for (uint8_t i = 0; i < 7; i++) {
            flush(yeet);
            dispense_pill(slot_steps);
            sleep_ms(FALLTIME);
            sleep_ms(50);
            if (piezo_detected() == 0) { led_blink(5); } //BUG: Does not work with first pill for some reason, but should be fine for subsequent ones
            if (i < 6) { sleep_ms(5 * 1000); }
        }
    }

    return 0;
}
