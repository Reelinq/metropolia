#pragma once

#include <cstdint>
#include <hardware/pio.h>
#include <QuadratureEncoder.h>

// Rotary encoder read through a PIO state machine (pin B is pinA + 1).
class RotaryEncoder {
public:
    RotaryEncoder(PIO pio, uint stateMachine, uint pinA);

    // The IRQ tables keep a pointer to the encoder, so it must stay where it was constructed.
    RotaryEncoder(const RotaryEncoder&) = delete;
    RotaryEncoder& operator=(const RotaryEncoder&) = delete;

    // Pops the next queued signed step. Returns false when nothing is waiting.
    bool nextStep(int8_t& step);

private:
    QuadratureEncoder encoder_;
};
