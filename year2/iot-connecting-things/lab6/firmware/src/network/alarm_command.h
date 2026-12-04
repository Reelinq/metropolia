#pragma once

#include <cstddef>
#include <cstring> // MQTTClient.h uses strcmp/memcpy without including this itself
#include <MQTTClient.h>
#include "../core/device_state.h"

// Handles messages on the alarms/set topic. A valid command is applied to the DeviceState; the main
// loop then refreshes OLED/LEDs/status and the link publishes the result to alarms/reported
// (QoS 1, retained). Malformed or out-of-range commands are rejected without changing anything.
class AlarmCommandHandler {
public:
    explicit AlarmCommandHandler(DeviceState& state);
    ~AlarmCommandHandler();

    AlarmCommandHandler(const AlarmCommandHandler&) = delete;
    AlarmCommandHandler& operator=(const AlarmCommandHandler&) = delete;

    // Paho only accepts a plain function pointer (no user data), so this forwards to the live handler.
    static void onMessage(MQTT::MessageData& data);

    // True once after a command was applied, then false until the next one.
    bool takeApplied();

    // Parses {"lowAlarmC":<number>,"highAlarmC":<number>}. The MQTT payload has an explicit
    // length and no '\0', so it is copied into a terminated buffer first.
    static bool parse(const void* payload, std::size_t len, float& low, float& high);

private:
    void handle(MQTT::MessageData& data);

    static AlarmCommandHandler* active_;

    DeviceState& state_;
    bool applied_ = false;
};
