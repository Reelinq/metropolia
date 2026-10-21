#include <stdio.h>
#include <math.h>

#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/i2c.h"

#include "oled_drivers/ssd1306.h"

#define ADC_PIN 26 // GP26 = ADC0
#define ADC_ID 0 // ADC0
#define ADC_V 3.3 // V = 3.3V, the max voltage the ADC can read
#define EXPECTED_VOLTAGE 1.65

// ADC is 12 bits, which gives us 2^12 = 4096 possible values. Starting from 0, it is 4095.
#define ADC_MAX_VALUE 4095

#define I2C_PORT i2c0
#define I2C_FREQ_HZ 100000 // 100 kHz standard mode
#define I2C_SDA 4
#define I2C_SCL 5

// Convert ADC value to voltage
double adc_to_voltage(uint16_t adc_value) {
    double voltage = (adc_value * ADC_V) / ADC_MAX_VALUE;
    return round(voltage * 100.0) / 100.0;
}

int main() {
    stdio_init_all();

    adc_init();
    adc_gpio_init(ADC_PIN);
    adc_select_input(ADC_ID);

    i2c_init(I2C_PORT, I2C_FREQ_HZ);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    ssd1306_t oled;

    ssd1306_init(
        &oled,
        128,
        64,
        0x3C,
        I2C_PORT
    );

    double max_abs_diff = 0.0;
    double sum_abs_diff = 0.0;
    uint32_t count = 0;

    while (1) {
        uint16_t value = adc_read();
        double voltage = adc_to_voltage(value);

        double diff = fabs(voltage - EXPECTED_VOLTAGE);
        if (diff > max_abs_diff) max_abs_diff = diff;

        count++;
        sum_abs_diff += diff;
        double mean_abs_diff = sum_abs_diff / count;

        char line1[32];
        char line2[32];
        char line3[32];

        sprintf(line1, "ADC value: %u", value);
        sprintf(line2, "Voltage: %.2f V", voltage);
        sprintf(line3, "Max diff: %.2f V", max_abs_diff);

        printf("Mean Diff: %.2f V \n", mean_abs_diff);

        ssd1306_clear(&oled);

        ssd1306_draw_string(&oled, 0, 0, 1, line1);
        ssd1306_draw_string(&oled, 0, 16, 1, line2);
        ssd1306_draw_string(&oled, 0, 32, 1, line3);

        ssd1306_show(&oled);

        sleep_ms(1000);
    }
}