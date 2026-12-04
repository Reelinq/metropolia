#include "rotary_encoder.h"

RotaryEncoder::RotaryEncoder(PIO pio, uint stateMachine, uint pinA) : encoder_(pio, stateMachine, pinA) {
    encoder_.init();
}

bool RotaryEncoder::nextStep(int8_t& step) {
    uint8_t raw = 0;
    if (!encoder_.buffer().pop(raw)) return false;
    step = static_cast<int8_t>(raw);
    return true;
}
