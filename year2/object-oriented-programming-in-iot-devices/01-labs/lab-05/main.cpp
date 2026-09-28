#include "pico/stdlib.h"
#include "ButtonLedPair.h"

int main() {
	stdio_init_all();

	ButtonLedPair pair_sw2_led1(7, 22);
	ButtonLedPair pair_sw1_led2(8, 21);
	ButtonLedPair pair_sw0_led3(9, 20);

	while (true) {
		pair_sw2_led1.update();
		pair_sw1_led2.update();
		pair_sw0_led3.update();

		sleep_ms(10);
	}
}
