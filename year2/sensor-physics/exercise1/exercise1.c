#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/adc.h"

#define ADC_PIN 26 // GP26 = ADC0
#define ADC_ID 0 // ADC0

int main() {
    stdio_init_all();

    adc_init();
    adc_gpio_init(ADC_PIN);
    adc_select_input(ADC_ID);

    while (1) {
        uint16_t value = adc_read();
        printf("ADC value: %u\n", value);
        sleep_ms(1000);
    }
}