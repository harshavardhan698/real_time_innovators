#include <stdio.h>
#include <unistd.h>
#include <sys/neutrino.h>

#include "../include/gpio.h"

#define BUZZER 25

int main()
{
    // pin this process to core 1 using QNX ThreadCtl for dedicated timing
    ThreadCtl(_NTO_TCTL_RUNMASK, (void*)0x2);

    gpio_init();

    gpio_set_output(BUZZER);

    printf("MEDIA PLAYER RUNNING ON CORE 1\n");

    while(1)
    {
        gpio_write(BUZZER, 1);
        usleep(800);

        gpio_write(BUZZER, 0);
        usleep(800);
    }

    return 0;
}
