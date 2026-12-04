#include "application.h"

Application::Application() {
    // First reading and screen, so the UI is visible before the (blocking) Wi-Fi join.
    state_.temperatureC = sensor_.readCelsius();
    updateStatus();
    view_.render(state_, status_, editor_);
}

void Application::run() {
    nextSample_ = get_absolute_time();
    while (true) {
        sampleTemperature();
        handleEncoder();
        handleButtons();
        handleRemoteUpdate();
        refresh();
        link_.step(status_); // ~10 ms per call: services lwIP and Paho's yield() and paces the loop
    }
}

void Application::sampleTemperature() {
    if (!time_reached(nextSample_)) return;
    nextSample_ = delayed_by_ms(nextSample_, sampleIntervalMs);
    state_.temperatureC = sensor_.readCelsius();
    statusDirty_ = true;
}

void Application::handleEncoder() {
    int8_t step = 0;
    while (encoder_.nextStep(step)) {
        editor_.nudge(step);
        redrawNeeded_ = true;
    }
}

void Application::handleButtons() {
    if (lowButton_.justPressed()) {
        editor_.select(Field::Low);
        redrawNeeded_ = true;
    }
    if (highButton_.justPressed()) {
        editor_.select(Field::High);
        redrawNeeded_ = true;
    }
    if (confirmButton_.justPressed()) {
        if (editor_.confirm()) {
            statusDirty_ = true; // the new thresholds are also reported (reportPending)
        }
        redrawNeeded_ = true;
    }
}

void Application::handleRemoteUpdate() {
    if (!link_.takeRemoteUpdate()) return;
    editor_.resync();
    statusDirty_ = true;
    redrawNeeded_ = true;
}

void Application::refresh() {
    if (statusDirty_) {
        updateStatus();
        statusDirty_ = false;
        redrawNeeded_ = true;
    }
    if (redrawNeeded_) {
        view_.render(state_, status_, editor_);
        redrawNeeded_ = false;
    }
}

void Application::updateStatus() {
    status_ = alarm_logic::evaluate(state_.temperatureC, state_.lowAlarmC, state_.highAlarmC);
    leds_.show(status_);
}
