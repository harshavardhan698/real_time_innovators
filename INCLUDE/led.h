#ifndef LED_H
#define LED_H

// LED control layer for status indicators.
// This module uses the GPIO MMIO backend, so it works on QNX
// through the same low-level GPIO driver access.

void led_init();

void green_led_on();
void green_led_off();

void red_led_on();
void red_led_off();

#endif
