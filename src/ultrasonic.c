#include <unistd.h>
#include <sys/neutrino.h>

#include "../include/gpio.h"
#include "../include/ultrasonic.h"

#define TRIG 23
#define ECHO 24

void ultrasonic_init()
{
    // trigger pin is output, echo pin is input
    gpio_set_output(TRIG);
    gpio_set_input(ECHO);
}

float get_distance()
{
    uint64_t start;
    uint64_t end;

    // send a short ultrasonic pulse using direct GPIO control
    gpio_write(TRIG, 0);
    usleep(2);

    gpio_write(TRIG, 1);
    usleep(10);
    gpio_write(TRIG, 0);

    // wait for the echo signal; ClockCycles() is a QNX timer API
    while(gpio_read(ECHO) == 0);
    start = ClockCycles();

    while(gpio_read(ECHO) == 1);
    end = ClockCycles();

    // convert clock cycles to microseconds, then to distance
    double time_us = (double)(end - start) / 1000.0;
    return time_us / 58.0;
}
