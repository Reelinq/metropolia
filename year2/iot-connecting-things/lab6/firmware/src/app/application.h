#pragma once

#include <pico/stdlib.h>
#include <alarm_logic/alarm_logic.hpp>
#include "../board_pins.h"
#include "../core/device_state.h"
#include "../hardware/button.h"
#include "../hardware/rotary_encoder.h"
#include "../hardware/status_leds.h"
#include "../hardware/temperature_sensor.h"
#include "../network/mqtt_link.h"
#include "../ui/oled_view.h"
#include "../ui/threshold_editor.h"

// Wires the device together and runs the main loop: sample the temperature, handle the local
// inputs and remote commands, refresh the LEDs and OLED, then give the network its turn.
class Application {
public:
    Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    [[noreturn]] void run();

private:
    static constexpr int sampleIntervalMs = 1000;

    void sampleTemperature();
    void handleEncoder();
    void handleButtons();
    void handleRemoteUpdate(); // A valid MQTT command takes the same path as a local change.
    void refresh();
    void updateStatus();

    // Members are declared in hardware bring-up order: ADC, display (I2C1), encoder, buttons, LEDs.
    DeviceState state_;
    TemperatureSensor sensor_;
    OledView view_;
    RotaryEncoder encoder_{pio0, 0, board::encoder_a};
    Button lowButton_{board::button_low};
    Button highButton_{board::button_high};
    Button confirmButton_{board::button_confirm};
    StatusLeds leds_;
    ThresholdEditor editor_{state_};
    MqttLink link_{state_};

    alarm_logic::Status status_ = alarm_logic::Status::Normal;
    absolute_time_t nextSample_ = nil_time;
    bool statusDirty_ = false;     // temperature or thresholds changed: re-evaluate status and LEDs
    bool redrawNeeded_ = false;
};
