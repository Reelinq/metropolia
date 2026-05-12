#include "pico/stdlib.h"
#include "config.h"
#include "init.h"
#include "motorfunctions.h"
#include "ledfunctions.h"
#include "buttonfunctions.h"
#include "piezofunctions.h"

int main(void) {
    init_everything();

    int steps = 0;
    int slot_steps = 0;

    while (true) {
        wait_for_button(LED_WAIT_BLINK, PIN_SW0);
        uint16_t steps_per_rev = calibrate(&steps, 3, &slot_steps);
        wait_for_button(LED_WAIT_ON, PIN_SW1);

        for (uint8_t i = 0; i < 7; i++) {
            sleep_ms(SECONDS_BETWEEN_PILLS * 1000);
            dispense_pill(1, steps, slot_steps, steps_per_rev);

            if (!piezo_detected()) {
                led_blink(5);
            }
        }
    }

    return 0;
}
