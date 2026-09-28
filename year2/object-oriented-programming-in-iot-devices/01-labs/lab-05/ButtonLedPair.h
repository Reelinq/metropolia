#pragma once

#include <cstdint>
#include "GPIOPin.h"

class ButtonLedPair {
	public:
		ButtonLedPair(int button_pin, int led_pin);
		void update();
	private:
		GPIOPin button;
		GPIOPin led;
		bool led_on = false;
		uint32_t timer_ms = 0;
};
