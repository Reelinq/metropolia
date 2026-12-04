#include "device_state.h"

#include <cstdio>

bool DeviceState::applyThresholds(float low, float high, char* why, std::size_t size) {
    if (low < minThresholdC || low > maxThresholdC || high < minThresholdC || high > maxThresholdC) {
        std::snprintf(why, size, "Range %.0f..%.0f C", minThresholdC, maxThresholdC);
        return false;
    }
    if (low >= high) {
        std::snprintf(why, size, "Need LOW < HIGH");
        return false;
    }
    why[0] = '\0';
    lowAlarmC = low;
    highAlarmC = high;
    reportPending = true; // confirm the applied values on alarms/reported
    return true;
}
