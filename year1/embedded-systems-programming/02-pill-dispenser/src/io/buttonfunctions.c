#include "buttonfunctions.h"

void wait_for_button(wait_led_mode mode, int sw_pin) {
    int counter = 0;
    while (gpio_get(sw_pin) != 0) {
        switch (mode) {
            case LED_WAIT_BLINK:
                if (counter == LED_BLINK_INTERVAL_MS) {
                    gpio_put(PIN_LED0, !gpio_get(PIN_LED0));
                    counter = 0;
                }
                counter++;
                sleep_ms(1);
                break;
            case LED_WAIT_ON:
                gpio_put(PIN_LED0, 1);
                sleep_ms(1);
                break;
        }
    }
    gpio_put(PIN_LED0, 0);
}
