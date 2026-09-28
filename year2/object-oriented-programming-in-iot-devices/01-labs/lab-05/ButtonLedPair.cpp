#include "ButtonLedPair.h"

ButtonLedPair::ButtonLedPair(int button_pin, int led_pin)
	: button(button_pin, true, true, true), led(led_pin, false) {}

void ButtonLedPair::update() {
	const bool pressed = button.read();

	if (pressed) {
		if (!led_on) {
			led.write(true);
			led_on = true;
		}
		timer_ms = 0;
		return;
	}

	if (!led_on) { return; }

	timer_ms += 10;
	if (timer_ms >= 1000) {
		led.write(false);
		led_on = false;
		timer_ms = 0;
	}
}
