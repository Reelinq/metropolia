#include "alarm_command.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

AlarmCommandHandler* AlarmCommandHandler::active_ = nullptr;

AlarmCommandHandler::AlarmCommandHandler(DeviceState& state) : state_(state) {
    active_ = this;
}

AlarmCommandHandler::~AlarmCommandHandler() {
    if (active_ == this) active_ = nullptr;
}

void AlarmCommandHandler::onMessage(MQTT::MessageData& data) {
    if (active_) active_->handle(data);
}

bool AlarmCommandHandler::takeApplied() {
    const bool applied = applied_;
    applied_ = false;
    return applied;
}

bool AlarmCommandHandler::parse(const void* payload, std::size_t len, float& low, float& high) {
    char buf[96];
    if (len == 0 || len >= sizeof(buf)) return false;
    std::memcpy(buf, payload, len);
    buf[len] = '\0';

    const char* p = buf;
    auto skip = [&p] { while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p; };
    bool haveLow = false, haveHigh = false;

    skip();
    if (*p++ != '{') return false;
    while (true) {
        skip();
        if (*p++ != '"') return false;
        const char* key = p;
        while (*p && *p != '"') ++p;
        if (*p != '"') return false;
        const std::size_t keyLen = static_cast<std::size_t>(p - key);
        ++p;
        skip();
        if (*p++ != ':') return false;
        skip();

        const char* numEnd = p; // plain JSON number characters only (no "nan", "inf", hex)
        while (*numEnd && std::strchr("+-.0123456789eE", *numEnd)) ++numEnd;
        char* end = nullptr;
        const float v = std::strtof(p, &end);
        if (numEnd == p || end != numEnd || !std::isfinite(v)) return false;
        p = numEnd;

        if (keyLen == 9 && !std::strncmp(key, "lowAlarmC", 9) && !haveLow) {
            low = v;
            haveLow = true;
        } else if (keyLen == 10 && !std::strncmp(key, "highAlarmC", 10) && !haveHigh) {
            high = v;
            haveHigh = true;
        } else {
            return false; // unknown or duplicate field
        }

        skip();
        if (*p == ',') { ++p; continue; }
        if (*p == '}') { ++p; break; }
        return false;
    }
    skip();
    return *p == '\0' && haveLow && haveHigh;
}

void AlarmCommandHandler::handle(MQTT::MessageData& data) {
    float low = 0, high = 0;
    char why[20];
    if (!parse(data.message.payload, data.message.payloadlen, low, high)) {
        std::puts("[CMD] rejected: malformed or incomplete payload");
        return;
    }
    if (!state_.applyThresholds(low, high, why, sizeof(why))) {
        std::printf("[CMD] rejected: %s\n", why);
        return;
    }
    std::printf("[CMD] applied low=%.1f high=%.1f\n", low, high);
    applied_ = true;
}
