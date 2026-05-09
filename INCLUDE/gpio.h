#ifndef GPIO_H
#define GPIO_H

// GPIO access helpers for the QNX environment.
// Uses direct MMIO via /dev/mem and mmap to control GPIO pins.

void gpio_init();

void gpio_set_output(int pin);

void gpio_set_input(int pin);

void gpio_write(int pin, int value);

int gpio_read(int pin);

#endif
