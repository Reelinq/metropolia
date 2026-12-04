#pragma once

#include <cstring> // MQTTClient.h uses strcmp/memcpy without including this itself
#include <memory>
#include <pico/stdlib.h>
#include <lwip/ip_addr.h>
#include <lwip/tcp.h>
#include <pico_mqtt/IPStack.h>
#include <pico_mqtt/Countdown.h>
#include <MQTTClient.h>
#include <alarm_logic/alarm_logic.hpp>
#include "../core/device_state.h"
#include "alarm_command.h"

// Keeps the device connected to the MQTT broker: Wi-Fi, then TCP, then the MQTT session, and
// publishes alarms/reported and telemetry.
class MqttLink {
public:
    explicit MqttLink(DeviceState& state);

    MqttLink(const MqttLink&) = delete;
    MqttLink& operator=(const MqttLink&) = delete;

    // One pass of the connection state machine (~10 ms): services lwIP, Paho's keepalive and
    // incoming messages, so it also paces the main loop.
    void step(alarm_logic::Status status);

    // True once after a valid alarms/set command was applied to the DeviceState.
    bool takeRemoteUpdate();

private:
    using MqttClient = MQTT::Client<IPStack, Countdown>;

    static constexpr int reconnectDelayMs = 3000; // after dropping a live session
    static constexpr int wifiRetryMs = 10000;
    static constexpr int tcpRetryMs = 5000;
    static constexpr int tcpTimeoutMs = 5000;
    static constexpr int commandTimeoutMs = 2000; // Paho default is 30 s
    static constexpr int keepAliveS = 30;
    static constexpr int telemetryPeriodMs = 3000;

    void initTransport();
    static int wifiStatus();
    static void idle();
    tcp_pcb* brokerPcb() const;

    // Throws the session away and schedules a reconnect.
    void drop(const char* why);

    // 1. Wi-Fi. Without a link there is no TCP/MQTT attempt. Returns true when the link is up.
    bool ensureWifi();

    // 2. TCP. tcp_connect() returning ERR_OK only means "started", so wait for ESTABLISHED.
    // Returns true when the connection to the broker is established.
    bool ensureTcp();
    void startTcpConnect();

    // 3. MQTT CONNECT + subscribe, only with an established TCP connection.
    // Returns false if the setup failed (the session was dropped).
    bool ensureMqtt();
    int subscribeToCommands();

    // Applied thresholds, QoS 1, retained. Returns false if the publish failed (session dropped).
    bool publishReported();

    // Temperature and alarm status every 3 s, QoS 0.
    void publishTelemetry(alarm_logic::Status status);

    DeviceState& state_;
    AlarmCommandHandler commands_;

    // IPStack holds a 2 KB buffer, so it lives on the heap rather than on the stack.
    std::unique_ptr<IPStack> transport_;
    std::unique_ptr<MqttClient> client_;
    ip_addr_t brokerIp_{};
    absolute_time_t retryAt_ = nil_time;
    absolute_time_t telemetryAt_ = nil_time;
    absolute_time_t tcpDeadline_ = nil_time;
    bool wifiUp_ = false;
    bool connecting_ = false;
};
