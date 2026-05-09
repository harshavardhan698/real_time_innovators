#include "../include/gpio.h"
#include "../include/led.h"

#define GREEN_LED 26
#define RED_LED 16

void led_init()
{
    // prepare the status LEDs so they can be turned on and off
    // LED control is performed through the same GPIO MMIO backend
    gpio_set_output(GREEN_LED);
    gpio_set_output(RED_LED);
}

void green_led_on()
{
    gpio_write(GREEN_LED, 1);
}

void green_led_off()
{
    gpio_write(GREEN_LED, 0);
}

void red_led_on()
{
    gpio_write(RED_LED, 1);
}

void red_led_off()
{
    gpio_write(RED_LED, 0);
}
