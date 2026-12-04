#pragma once

#include <cstdint>
#include <memory>
#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>
#include <pico_display/ssd1306.h>
#include <alarm_logic/alarm_logic.hpp>
#include "../core/device_state.h"
#include "threshold_editor.h"

// The 128x64 SSD1306 OLED on I2C1 (SDA GP14, SCL GP15).
class OledView {
public:
    OledView();

    void render(const DeviceState& state, alarm_logic::Status status, const ThresholdEditor& editor);

private:
    static constexpr unsigned int i2cInstance = 1;
    static constexpr unsigned int sdaPin = 14;
    static constexpr unsigned int sclPin = 15;
    static constexpr unsigned int i2cSpeedHz = 400000;
    static constexpr uint8_t i2cAddress = 0x3C;
    static constexpr uint16_t width = 128;
    static constexpr uint16_t height = 64;

    std::shared_ptr<PicoI2CBus> bus_;
    std::shared_ptr<PicoI2CDevice> device_;
    ssd1306 display_;
};
