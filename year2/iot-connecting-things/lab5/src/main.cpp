#include <pico/stdlib.h>
#include <hardware/adc.h>
#include <hardware/gpio.h>

#include <memory>
#include <cstdio>

#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>
#include <pico_display/ssd1306.h>

#include <QuadratureEncoder.h>
#include <alarm_logic/alarm_logic.hpp>

#include "board_pins.hpp"

enum class Field { Low, High };

struct Button {
	explicit Button(uint pinNumber) : pin(pinNumber) {
		gpio_init(pin);
		gpio_set_dir(pin, GPIO_IN);
		gpio_pull_up(pin);
	}

	uint pin;
	bool stable = false;
	bool lastRaw = false;
	absolute_time_t changedAt = get_absolute_time();
};

static bool button_pressed(Button& button) {
	constexpr int64_t debounceUs = 25000;
	const bool raw = !gpio_get(button.pin); // true if pressed
	const absolute_time_t now = get_absolute_time();

	if (raw != button.lastRaw) {
		button.lastRaw = raw;
		button.changedAt = now;
		return false;
	}

	if (raw != button.stable &&
		absolute_time_diff_us(button.changedAt, now) >= debounceUs) {
		button.stable = raw;
		return raw;
	}

	return false;
}

static float read_die_temperature_c() {
	constexpr float adcToVolts = 3.3f / (1 << 12);
	const uint16_t raw = adc_read();
	const float volts = raw * adcToVolts;
	return 27.0f - (volts - 0.706f) / 0.001721f;
}

static void set_leds(alarm_logic::Status status) {
	gpio_put(board::led_low, status == alarm_logic::Status::Low);
	gpio_put(board::led_normal, status == alarm_logic::Status::Normal);
	gpio_put(board::led_high, status == alarm_logic::Status::High);
}

static void render(ssd1306& display, float temperatureC, float lowC,
                   float highC, Field selected, float draftC,
                   alarm_logic::Status status, const char* message) {
	char line[20];

	display.fill(0);

	std::snprintf(line, sizeof(line), "Temp: %.1f C", temperatureC);
	display.text(line, 0, 0);

	std::snprintf(line, sizeof(line), "%c Low:  %.1f C",
	              selected == Field::Low ? '>' : ' ', lowC);
	display.text(line, 0, 10);

	std::snprintf(line, sizeof(line), "%c High: %.1f C",
	              selected == Field::High ? '>' : ' ', highC);
	display.text(line, 0, 20);

	std::snprintf(line, sizeof(line), "Draft: %.1f C", draftC);
	display.text(line, 0, 30);

	display.text(alarm_logic::to_string(status), 0, 40);
	display.text(message, 0, 50);

	display.show();
}

int main() {
	stdio_init_all();

	adc_init();
	adc_set_temp_sensor_enabled(true);
	adc_select_input(4); // ADC4 is the internal temperature sensor

	// Temperature alarm thresholds
	float lowThreshold = 15.0f;
	float highThreshold = 30.0f;

	// Configuration constants
	constexpr float stepC = 0.5f;
	constexpr float minThresholdC = 0.0f;
	constexpr float maxThresholdC = 60.0f;

	// Low is higher, so it is selected by default, because I can
	Field selected = Field::Low;
	float draft = lowThreshold;

	char message[20] = "";

	// Initialize I2C bus and the display
	auto bus = std::make_shared<PicoI2CBus>(1, 14, 15, 400000);
	auto device = std::make_shared<PicoI2CDevice>(bus, 0x3C);
	ssd1306 display(device, 128, 64);

	QuadratureEncoder encoder(pio0, 0, board::encoder_a);
	encoder.init();

	Button lowButton(board::button_low);
	Button highButton(board::button_high);
	Button confirmButton(board::button_confirm);

	for (int pin : {board::led_low, board::led_normal, board::led_high}) {
		gpio_init(pin);
		gpio_set_dir(pin, GPIO_OUT);
		gpio_put(pin, false);
	}

	constexpr uint32_t sampleIntervalMs = 1000;
	absolute_time_t nextSample = get_absolute_time();

	float temperatureC = 0.0f;

	alarm_logic::Status status = alarm_logic::Status::Normal;
	bool reevaluate = false;
	bool redraw = false;

	while (true) {
		if (time_reached(nextSample)) {
			nextSample = delayed_by_ms(nextSample, sampleIntervalMs);

			temperatureC = read_die_temperature_c();
			reevaluate = true;
		}

		uint8_t step = 0;
		while (encoder.buffer().pop(step)) {
			draft += static_cast<int8_t>(step) * stepC;
			message[0] = '\0';
			redraw = true;
		}

		if (button_pressed(lowButton)) {
			selected = Field::Low;
			draft = lowThreshold;
			message[0] = '\0';
			redraw = true;
		}

		if (button_pressed(highButton)) {
			selected = Field::High;
			draft = highThreshold;
			message[0] = '\0';
			redraw = true;
		}

		if (button_pressed(confirmButton)) {
			const float newLow = selected == Field::Low ? draft : lowThreshold;
			const float newHigh = selected == Field::High ? draft : highThreshold;

			if (draft < minThresholdC || draft > maxThresholdC) {
				std::snprintf(message, sizeof(message), "Range %.0f..%.0f C",
				              minThresholdC, maxThresholdC);
			} else if (newLow >= newHigh) {
				std::snprintf(message, sizeof(message), "Need LOW < HIGH");
			} else {
				lowThreshold = newLow;
				highThreshold = newHigh;
				message[0] = '\0';
				reevaluate = true;
			}
			redraw = true;
		}

		if (reevaluate) {
			status = alarm_logic::evaluate(
				temperatureC, lowThreshold, highThreshold);
			set_leds(status);
			reevaluate = false;
			redraw = true;
		}

		if (redraw) {
			render(display, temperatureC, lowThreshold, highThreshold,
			       selected, draft, status, message);
			redraw = false;
		}

		sleep_ms(10);
	}
}
