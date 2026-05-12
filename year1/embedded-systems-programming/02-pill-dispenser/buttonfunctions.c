#include "buttonfunctions.h"

void wait_for_button(void) { // Wait for button press with LED blinking
    int counter = 0;
    while (gpio_get(PIN_SW0) != 0) {
        if (counter == LED_BLINK_INTERVAL_MS) { // Define interval in config.h
            gpio_put(PIN_LED0, !gpio_get(PIN_LED0));
            counter = 0;
        }
        counter++;
        sleep_ms(1);
    }
    gpio_put(PIN_LED0, 0); // Ensure LED is off when button is pressed
}
