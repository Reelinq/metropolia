#include "GPIOPin.h"

#include "hardware/gpio.h"

uint32_t GPIOPin::pins_in_use = 0;
namespace { constexpr int MAX_PIN = 29; }

GPIOPin::GPIOPin(int pin, bool input, bool pullup, bool invert)
	: pin_number(pin), is_input(input), dormant(true) {

	if (pin < 0 || pin > MAX_PIN) { return; }

	const uint32_t bit = 1u << pin;
	if (pins_in_use & bit) { return; }

	pins_in_use |= bit;
	dormant = false;

	gpio_init(pin);
	gpio_set_dir(pin, input ? GPIO_IN : GPIO_OUT);

	if (input) {
		if (pullup) { gpio_pull_up(pin); }
		else { gpio_disable_pulls(pin); }
		gpio_set_inover(pin, invert ? GPIO_OVERRIDE_INVERT : GPIO_OVERRIDE_NORMAL);
	} else {
		gpio_set_outover(pin, invert ? GPIO_OVERRIDE_INVERT : GPIO_OVERRIDE_NORMAL);
	}
}

GPIOPin::~GPIOPin() {
	if (dormant) { return; }
	const uint32_t bit = 1u << pin_number;
	pins_in_use &= ~bit;
	gpio_deinit(pin_number);
}

bool GPIOPin::read() {
	if (dormant) { return false; }
	return gpio_get(pin_number);
}

void GPIOPin::write(bool value) {
	if (dormant || is_input) { return; }
	gpio_put(pin_number, value);
}

GPIOPin::operator bool() {
	return !dormant;
}
