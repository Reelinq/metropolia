#include <stdio.h>
#include "pico/stdlib.h"
#include <string.h>

__attribute__(( naked )) int prt(const char *a)
{
	asm volatile
   (
   	"push { r4, lr } \n" // we need to save return address because we call another subroutine

   	// Reservers 8, while only 4 is needed because of the AAPCS requirment
   	"sub sp, sp, #8 \n" // reserve 8 bytes of space in stack pointer

   	"mov r1, #0 \n" // r1 = 0
   	"str r1, [sp, #0] \n" // counter = 0, kept in memory since r0-r3 will be overwritten

   	"mov r4, r0 \n" // save string pointer into r4, as r0 will get overwritten

   	"conversion: \n"
   		"ldrb r0, [r4] \n" // load the byte currently pointed at by r4 into r0
   		"cmp r0, #0 \n" // is it the end of string (0 terminator)?
   		"beq done \n" // if yes, jump to done

   		"cmp r0, #0x41 \n" // is char < 'A' ?
   		"blo printing \n" // if yes, skip conversion
   		"cmp r0, #0x5A \n" // is char > 'Z' ?
   		"bhi printing \n" // if yes, skip conversion
   		"add r0, r0, #0x20 \n" // convert to lower case

   	"printing: \n"
   		"bl putchar \n" // print char that is currently in r0

   		// counter = counter + 1
   		"ldr r1, [sp, #0] \n" // reload the counter (putchar may have clobbered r1 too)
   		"add r1, r1, #1 \n" // counter++
   		"str r1, [sp, #0] \n" // store the updated counter back to memory

   		// r4++
   		"add r4, r4, #1 \n" // advance pointer to the next character

   		// goto 1:
   		"b conversion \n" // repeat the loop

   	"done: \n"
   		"ldr r0, [sp, #0] \n" // load the final counter into r0 as return value
   		"add sp, sp, #8 \n"   // free the stack space we borrowed
   		"pop { r4, pc } \n" // cortex-M0 requires popping to PC if LR was pushed
   		// popping to PC will cause return from subroutine (~same as "bx lr")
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
	len = prt(test1);
	if(strcmp(test1, test2)) {
		fail(); // error - string modified
	}
	if(len != 22) {
		fail(); // error - incorrect length returned
	}
	char test3[] = "Johnny Ca$h:Live @Folsom\n";
	const char test4[] = "Johnny Ca$h:Live @Folsom\n";
	len = prt(test3);
	if(strcmp(test3, test4)) {
        fail(); // error - string modified
	}
	if(len != 25) {
		fail(); // error - incorrect length returned
	}

	char test5[] = "If you like to gamble, I tell you I'm your man\n";
	const char test6[] = "If you like to gamble, I tell you I'm your man\n";
	len = prt(test5);
	if(strcmp(test5, test6)) {
        fail(); // error - string modified
	}
	if(len != 47) {
		fail(); // error - incorrect length returned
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
