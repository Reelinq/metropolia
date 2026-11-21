#include <pico/stdlib.h>

#include <memory>
#include <cstdio>

#include <pico_i2c/PicoI2CBus.h>
#include <pico_i2c/PicoI2CDevice.h>
#include <pico_display/ssd1306.h>

#include <alarm_logic/alarm_logic.hpp>

int main() {
	stdio_init_all();

	// Temperature alarm thresholds.
	constexpr float lowThreshold = 15.0f;
	constexpr float highThreshold = 30.0f;

	// Simulated temperatures in tenths of a degree Celsius.
	constexpr int temperatures[] = {120, 150, 234, 300, 325};
	constexpr int numberOfTemperatures =
		sizeof(temperatures) / sizeof(temperatures[0]);

	// Initialize I2C bus and the display
	auto bus = std::make_shared<PicoI2CBus>(1, 14, 15, 400000); // I2C1, GP14 SDA, GP15 SCL, 400 kHz
	auto device = std::make_shared<PicoI2CDevice>(bus, 0x3C);
	ssd1306 display(device, 128, 64);

	int index = 0;

	while (true) {
		int temperatureTenths = temperatures[index];
		float temperatureC = temperatureTenths / 10.0f;

		auto status = alarm_logic::evaluate(
			temperatureC,
			lowThreshold,
			highThreshold
		);

		char temperatureText[32];

		std::snprintf(
			temperatureText,
			sizeof(temperatureText),
			"Temp: %d.%d C",
			temperatureTenths / 10,
			temperatureTenths % 10
		);

		display.fill(0);
		display.text("IoT Alarm System", 0, 0);
		display.text(temperatureText, 0, 20);
		display.text(alarm_logic::to_string(status), 0, 40);
		display.show();

		index = (index + 1) % numberOfTemperatures;

		sleep_ms(2000);
	}
}
