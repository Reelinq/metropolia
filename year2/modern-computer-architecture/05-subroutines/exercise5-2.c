#include <stdio.h>
#include "pico/stdlib.h"
#include <string.h>

__attribute__(( naked )) void reverse(char *a)
{
	// the pointer to a character array is passed to the
	// subroutine in R0
	// remember to follow AAPCS:
	// push any register above r3 at the beginning and pop the same registers at the end
	// note: lr needs to be pushed because we are calling another subroutine
    // cortex-M0 requires popping to PC if LR was pushed. See the code below
	asm volatile
	(
		"push { r4, lr } \n" // we need to save return address because we call another subroutine

		"mov r4, r0 \n" // save string pointer into r4, as r0 will get overwritten

		"loop: \n"
			"ldrb r0, [r4] \n" // load the byte currently pointed at by r4 into r0
			"cmp r0, #0 \n" // is it the end of string (0 terminator)?
			"beq done \n" // if yes, jump to done

			"cmp r0, #0x41 \n" // is char < 'A' ?
			"blo write \n" // if yes, skip conversion

			"cmp r0, #0x5B \n" // is char < '[' ?
			"blo uppercase \n" // if yes, apply uppercase convertion

			"cmp r0, #0x61 \n" // is char < 'a' ?
			"blo write \n" // if yes, skip conversion

			"cmp r0, #0x7B \n" // is char < '{' ?
			"blo lowercase \n" // if yes, apply lowercase convertion

			"b write \n" // skip conversion for other chars

		"write: \n"
			"strb r0, [r4] \n"   // write the (possibly converted) char back into the string

			// r4++
			"add r4, r4, #1 \n" // advance pointer to the next character

			"b loop \n" // repeat the loop

		"uppercase: \n"
			"mov r1, #(0x41+0x5A) \n" // r1 = 'A' + 'Z'
			"sub r0, r1, r0 \n" // r0 = r1 - r0
			"b write \n"

		"lowercase: \n"
			"mov r1, #(0x61+0x7A) \n" // r1 = 'a' + 'z'
			"sub r0, r1, r0 \n" // r0 = r1 - r0
			"b write \n"

	   "done: \n"
			"pop { r4, pc } \n" // cortex-M0 requires popping to PC if LR was pushed
	);
}

void fail() {
    printf("Failed\n"); // set a break point here
    while(1) {
        tight_loop_contents();
    }
}

void ok() {
    printf("\nAll ok\n"); // set a break point here
}

int main(void) {

    const uint led_pin = 22;
    int len = 0;

    // Initialize LED pin
    gpio_init(led_pin);
    gpio_set_dir(led_pin, GPIO_OUT);

    // Initialize chosen serial port
    stdio_init_all();

	// TODO: insert code here
	printf("\nExercise5\n");

	char test1[] = "Computer Architecture\n";
	const char test2[] = "Computer Architecture\n";
	reverse(test1);
	puts(test1);
	reverse(test1);
	puts(test1);
	if(strcmp(test1, test2)) {
		fail(); // error - string modified
	}
	char test3[] = "Johnny Ca$h:Live @Folsom\n";
	const char test4[] = "Johnny Ca$h:Live @Folsom\n";
	reverse(test3);
	puts(test3);
	reverse(test3);
	puts(test3);
	if(strcmp(test3, test4)) {
        fail(); // error - string modified
	}

	char test5[] = "If you like to gamble, I tell you I'm your man\n";
	const char test6[] = "If you like to gamble, I tell you I'm your man\n";
	reverse(test5);
	puts(test5);
	reverse(test5);
	puts(test5);
	if(strcmp(test5, test6)) {
        fail(); // error - string modified
	}

    ok();

    // Loop forever and blink an LED to indicaste success
    while (true) {
        // Blink LED
        gpio_put(led_pin, true);
        sleep_ms(1000);
        gpio_put(led_pin, false);
        sleep_ms(1000);
    }
	return 0 ;
}
