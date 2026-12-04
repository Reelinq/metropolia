#pragma once

// The RP2040's internal temperature sensor on ADC channel 4.
class TemperatureSensor {
public:
    TemperatureSensor();

    float readCelsius() const;
};
