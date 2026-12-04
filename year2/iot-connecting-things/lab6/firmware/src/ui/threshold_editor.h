#pragma once

#include <cstdint>
#include "../core/device_state.h"

enum class Field { Low, High };

class ThresholdEditor {
public:
    static constexpr float stepC = 0.5f; // change per encoder step

    explicit ThresholdEditor(DeviceState& state);

    Field selected() const { return selected_; }
    float draftC() const { return draft_; }
    const char* message() const { return message_; }

    void nudge(int8_t steps);
    void select(Field field);

    // Reloads the draft from the applied value of the selected threshold.
    // Also used after a remote (MQTT) change, so both paths look the same on screen.
    void resync();

    // Tries to apply the draft to the selected threshold. On failure the reason is left in message().
    bool confirm();

private:
    void clearMessage() { message_[0] = '\0'; }

    DeviceState& state_;
    Field selected_ = Field::Low;
    float draft_;
    char message_[20] = "";
};
