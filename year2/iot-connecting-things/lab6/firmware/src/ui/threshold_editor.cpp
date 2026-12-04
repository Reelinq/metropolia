#include "threshold_editor.h"

ThresholdEditor::ThresholdEditor(DeviceState& state) : state_(state), draft_(state.lowAlarmC) {}

void ThresholdEditor::nudge(int8_t steps) {
    draft_ += steps * stepC;
    clearMessage();
}

void ThresholdEditor::select(Field field) {
    selected_ = field;
    resync();
}

void ThresholdEditor::resync() {
    draft_ = selected_ == Field::Low ? state_.lowAlarmC : state_.highAlarmC;
    clearMessage();
}

bool ThresholdEditor::confirm() {
    const float newLow = selected_ == Field::Low ? draft_ : state_.lowAlarmC;
    const float newHigh = selected_ == Field::High ? draft_ : state_.highAlarmC;
    return state_.applyThresholds(newLow, newHigh, message_, sizeof(message_));
}
