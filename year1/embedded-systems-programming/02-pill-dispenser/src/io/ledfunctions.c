#include "ledfunctions.h"

void led_blink(int8_t times) {
    for (int8_t i = 0; i < times; i++) {
        gpio_put(PIN_LED0, 1);
        sleep_ms(LED_BLINK_INTERVAL_MS);
        gpio_put(PIN_LED0, 0);
        sleep_ms(LED_BLINK_INTERVAL_MS);
    }
}
