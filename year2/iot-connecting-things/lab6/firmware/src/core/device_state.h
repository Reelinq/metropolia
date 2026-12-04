#pragma once

#include <cstddef>

// The one state of the device: OLED, LEDs, alarm logic and MQTT all read and update it.
struct DeviceState {
    static constexpr float minThresholdC = 0.0f;
    static constexpr float maxThresholdC = 60.0f;

    float temperatureC = 0;
    float lowAlarmC = 15;
    float highAlarmC = 30;
    bool reportPending = true; // thresholds changed (or the link came up): publish alarms/reported

    // The alarm-setting rules (range + LOW < HIGH), shared by the confirm button and MQTT.
    // Applies the values, or leaves them untouched and writes the reason into `why`.
    bool applyThresholds(float low, float high, char* why, std::size_t size);
};
