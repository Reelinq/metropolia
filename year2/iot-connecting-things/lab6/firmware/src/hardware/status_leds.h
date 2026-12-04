#pragma once

#include <alarm_logic/alarm_logic.hpp>

// The LOW / NORMAL / HIGH indicator LEDs. Exactly one is lit for a given alarm status.
class StatusLeds {
public:
    StatusLeds();

    void show(alarm_logic::Status status);
};
