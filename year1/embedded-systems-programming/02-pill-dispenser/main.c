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

        wait_for_button(LED_WAIT_ON, PIN_SW1);

        for (uint8_t i = 0; i < 7; i++) {
            dispense_pill(slot_steps);
            if (!piezo_detected()) led_blink(5);
            if (i < 6) sleep_ms(5 * 1000);
        }
    }

    return 0;
}
