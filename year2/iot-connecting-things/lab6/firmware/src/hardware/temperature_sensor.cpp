#include "temperature_sensor.h"

#include <hardware/adc.h>

TemperatureSensor::TemperatureSensor() {
    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(4); // ADC4 is the internal temperature sensor
}

float TemperatureSensor::readCelsius() const {
    constexpr float adcToVolts = 3.3f / (1 << 12);
    const float volts = adc_read() * adcToVolts;
    return 27.0f - (volts - 0.706f) / 0.001721f;
}
