#include <cstdio>
#include <pico/stdlib.h>
#include "app/application.h"

int main() {
    stdio_init_all();
    sleep_ms(1000);
    std::puts("Student Pico W MQTT starter");

    Application app;
    app.run();
}
