#include <stdio.h>
#include <math.h>

#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/i2c.h"

#include "oled_drivers/ssd1306.h"

#define V_AT_0C 0.3f
#define V_AT_55C 1.88f
#define T_LOW 0.1f
#define T_HIGH 51.0f
#define T_LOW_IDEAL 0.0
#define T_HIGH_IDEAL 55.0f

#define ADC_PIN 26 // GP26 = ADC0
#define ADC_ID 0
#define ADC_V 3.3 // V = 3.3V, the max voltage the ADC can read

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

double voltage_to_temperature(double voltage) {
    double slope = (T_HIGH - T_LOW) / (V_AT_55C - V_AT_0C);
    return T_LOW + slope * (voltage - V_AT_0C);
}

int main(void) {
    stdio_init_all();

    adc_init();
    adc_gpio_init(ADC_PIN);
    adc_select_input(ADC_ID);

    i2c_init(I2C_PORT, I2C_FREQ_HZ);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    ssd1306_t oled;

    ssd1306_init(
        &oled,
        128,
        64,
        0x3C,
        I2C_PORT
    );

    while (true) {
        uint16_t value = adc_read();
        double voltage = adc_to_voltage(value);
        double temperature = voltage_to_temperature(voltage);
        bool in_range = (temperature >= T_LOW_IDEAL && temperature <= T_HIGH_IDEAL);

        char line1[16];
        char line2[16];

        ssd1306_clear(&oled);

        if (in_range) {
            snprintf(line1, sizeof(line1), "T:%5.1fC", temperature);
        } else {
            snprintf(line1, sizeof(line1), "T:--.-C");
        }

        snprintf(line2, sizeof(line2), "V:%5.2fV", voltage);

        ssd1306_draw_string(&oled, 0, 0, 1, line1);
        ssd1306_draw_string(&oled, 0, 16, 1, line2);

        ssd1306_show(&oled);

        sleep_ms(1000);
    }

    return 0;
}