#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#include "../include/gpio.h"

#define GPIO_BASE 0xFE200000
#define BLOCK_SIZE 4096

volatile uint32_t *gpio = NULL;

void gpio_init()
{
    int fd;

    // map the GPIO peripheral into our process address space
    // on QNX, /dev/mem gives direct access to physical memory for MMIO
    fd = open("/dev/mem", O_RDWR | O_SYNC);

    if(fd < 0)
    {
        perror("open");
        printf("GPIO INIT FAILED\n");
        return;
    }

    gpio = mmap(NULL,
                BLOCK_SIZE,
                PROT_READ | PROT_WRITE,
                MAP_SHARED,
                fd,
                GPIO_BASE);

    close(fd);

    if(gpio == MAP_FAILED)
    {
        printf("GPIO mmap failed\n");

        gpio = NULL;

        return;
    }

    printf("GPIO mmap success\n");
}

void gpio_set_output(int pin)
{
    if(gpio == NULL)
        return;

    int reg = pin / 10;
    int shift = (pin % 10) * 3;

    gpio[reg] &= ~(7 << shift);
    gpio[reg] |= (1 << shift);
}

void gpio_set_input(int pin)
{
    if(gpio == NULL)
        return;

    int reg = pin / 10;
    int shift = (pin % 10) * 3;

    // clear the function bits for this pin to make it an input
    gpio[reg] &= ~(7 << shift);
}

void gpio_write(int pin, int value)
{
    if(gpio == NULL)
        return;

    if(value)
        gpio[7] = (1 << pin);
    else
        gpio[10] = (1 << pin);
}

int gpio_read(int pin)
{
    if(gpio == NULL)
        return 0;

    // read the GPIO input register for the requested pin
    return (gpio[13] & (1 << pin)) ? 1 : 0;
}
