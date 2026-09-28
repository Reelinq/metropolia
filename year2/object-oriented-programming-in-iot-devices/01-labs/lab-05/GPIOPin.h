#pragma once

#include <cstdint>

class GPIOPin {
	public:
		GPIOPin(int pin, bool input = true, bool pullup = true, bool invert = false);
		GPIOPin(const GPIOPin &) = delete; // Makes the object non-copyable
		~GPIOPin();
		bool read(); // reads the state of GPIO pin
		void write(bool value); // Sets the state of pin. Has no effect when pin is configured as input
		explicit operator bool(); // returns true if the pin is usable and false if dormant
	private:
		static uint32_t pins_in_use;
		int pin_number;
		bool is_input;
		bool dormant;
};
