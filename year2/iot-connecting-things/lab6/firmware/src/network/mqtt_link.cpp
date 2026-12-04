#include "mqtt_link.h"

#include <cstdio>
#include <pico/cyw43_arch.h>
#include <lwip/priv/tcp_priv.h> // tcp_active_pcbs: IPStack does not expose its TCP state
#include "../config.hpp"
#include "mqtt_topics.h"

MqttLink::MqttLink(DeviceState& state) : state_(state), commands_(state) {}

void MqttLink::step(alarm_logic::Status status) {
    if (!transport_) initTransport();

    if (!ensureWifi()) return;
    if (!ensureTcp()) return;
    if (!ensureMqtt()) return;

    if (client_->yield(10) < 0) {
        drop("MQTT session lost");
        return;
    }
    if (!publishReported()) return;
    publishTelemetry(status);
}

bool MqttLink::takeRemoteUpdate() {
    return commands_.takeApplied();
}

void MqttLink::initTransport() {
    transport_ = std::make_unique<IPStack>(WIFI_SSID, WIFI_PASSWORD);   // joins Wi-Fi
    if (!ipaddr_aton(MQTT_BROKER_IP, &brokerIp_)) std::puts("[TCP] MQTT_BROKER_IP is not valid");
}

int MqttLink::wifiStatus() {
    return cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA);
}

void MqttLink::idle() {
    cyw43_arch_poll();
    sleep_ms(10);
}

tcp_pcb* MqttLink::brokerPcb() const {
    for (tcp_pcb* p = tcp_active_pcbs; p; p = p->next)
        if (p->remote_port == MQTT_BROKER_PORT && ip_addr_cmp(&p->remote_ip, &brokerIp_)) return p;
    return nullptr;
}

void MqttLink::drop(const char* why) {
    std::printf("[NET] %s\n", why);
    client_.reset();
    if (tcp_pcb* p = brokerPcb()) tcp_abort(p);
    retryAt_ = make_timeout_time_ms(reconnectDelayMs);
}

bool MqttLink::ensureWifi() {
    if (wifiStatus() != CYW43_LINK_UP) {
        if (wifiUp_) {
            drop("Wi-Fi lost");
            wifiUp_ = false;
        }
        if (time_reached(retryAt_)) {
            std::printf("[WIFI] not connected (status %d), joining\n", wifiStatus());
            cyw43_arch_wifi_connect_async(WIFI_SSID, WIFI_PASSWORD, CYW43_AUTH_WPA2_AES_PSK);
            retryAt_ = make_timeout_time_ms(wifiRetryMs);
        }
        idle();
        return false;
    }
    if (!wifiUp_) {
        std::puts("[WIFI] up");
        wifiUp_ = true;
    }
    return true;
}

bool MqttLink::ensureTcp() {
    tcp_pcb* pcb = brokerPcb();
    if (!pcb || pcb->state != ESTABLISHED) {
        if (client_) {
            drop("TCP connection lost");
        } else if (pcb && time_reached(tcpDeadline_)) {
            std::puts("[TCP] timeout");
            tcp_abort(pcb);
            connecting_ = false;
            retryAt_ = make_timeout_time_ms(tcpRetryMs);
        } else if (!pcb && connecting_) {
            std::puts("[TCP] refused or reset");
            connecting_ = false;
            retryAt_ = make_timeout_time_ms(tcpRetryMs);
        } else if (!pcb && time_reached(retryAt_)) {
            startTcpConnect();
        }
        idle();
        return false;
    }
    if (connecting_) {
        std::puts("[TCP] established");
        connecting_ = false;
    }
    return true;
}

void MqttLink::startTcpConnect() {
    unsigned char junk[64];
    while (transport_->read(junk, sizeof junk, 0) > 0) {} // flush stale bytes from the previous session

    std::printf("[TCP] connecting to %s:%d\n", MQTT_BROKER_IP, MQTT_BROKER_PORT);
    const int err = transport_->connect(MQTT_BROKER_IP, MQTT_BROKER_PORT);
    if (err == ERR_OK) {
        connecting_ = true;
        tcpDeadline_ = make_timeout_time_ms(tcpTimeoutMs);
    } else {
        std::printf("[TCP] could not start, err=%d\n", err);
        retryAt_ = make_timeout_time_ms(tcpRetryMs);
    }
}

bool MqttLink::ensureMqtt() {
    if (client_) return true;

    client_ = std::make_unique<MqttClient>(*transport_, commandTimeoutMs);
    MQTTPacket_connectData opt = MQTTPacket_connectData_initializer;
    opt.MQTTVersion = 3;
    opt.clientID.cstring = const_cast<char*>(MQTT_CLIENT_ID);
    opt.keepAliveInterval = keepAliveS;
    int rc = client_->connect(opt);
    std::printf("[MQTT] CONNECT rc=%d\n", rc);
    if (rc == 0) rc = subscribeToCommands();
    if (rc != 0) {
        drop("MQTT setup failed");
        return false;
    }
    state_.reportPending = true; // report the thresholds after every connect
    telemetryAt_ = get_absolute_time();
    return true;
}

int MqttLink::subscribeToCommands() {
    unsigned char buf[64];
    MQTTString topic = MQTTString_initializer;
    topic.cstring = const_cast<char*>(topics::command);
    int qos = 1;
    const int len = MQTTSerialize_subscribe(buf, sizeof(buf), 0, 1, 1, &topic, &qos);
    int rc = (len > 0 && transport_->write(buf, len, 1000) == len) ? 0 : -1;
    if (rc == 0) rc = client_->setMessageHandler(topics::command, &AlarmCommandHandler::onMessage);
    std::printf("[SUB] %s rc=%d\n", topics::command, rc);
    return rc;
}

bool MqttLink::publishReported() {
    if (!state_.reportPending) return true;

    char payload[64];
    const int n = std::snprintf(payload, sizeof(payload), "{\"lowAlarmC\":%.1f,\"highAlarmC\":%.1f}",
                                state_.lowAlarmC, state_.highAlarmC);
    const int rc = client_->publish(topics::reported, payload, n, MQTT::QOS1, true);
    std::printf("[PUB] reported rc=%d\n", rc);
    if (rc != 0) {
        drop("publish failed");
        return false;
    }
    state_.reportPending = false;
    return true;
}

void MqttLink::publishTelemetry(alarm_logic::Status status) {
    if (!time_reached(telemetryAt_)) return;
    telemetryAt_ = make_timeout_time_ms(telemetryPeriodMs);

    char payload[64];
    const int n = std::snprintf(payload, sizeof(payload), "{\"temperatureC\":%.1f,\"alarmStatus\":\"%s\"}",
                                state_.temperatureC, alarm_logic::to_string(status));
    const int rc = client_->publish(topics::telemetry, payload, n, MQTT::QOS0, false);
    std::printf("[PUB] telemetry rc=%d %s\n", rc, payload);
    if (rc != 0) drop("publish failed");
}
