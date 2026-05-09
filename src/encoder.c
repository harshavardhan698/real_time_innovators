#include <stdio.h>

#include "../include/gpio.h"
#include "../include/motor.h"
#include "../include/encoder.h"

#define CLK 17
#define DT 27

static int lastCLK;

void encoder_init()
{
    // configure the rotary encoder pins as inputs
    gpio_set_input(CLK);
    gpio_set_input(DT);

    // remember the initial clock state so we can detect changes
    lastCLK = gpio_read(CLK);
}

// this routine samples the encoder in the main loop and adjusts speed
// it relies on GPIO reads from the QNX-enabled GPIO driver layer

void encoder_task()
{
    int currentCLK = gpio_read(CLK);

    if(currentCLK != lastCLK)
    {
        // detect rotation direction using the DT channel
        if(gpio_read(DT) != currentCLK)
        {
            motorSpeed += 5;
            if(motorSpeed > 100)
                motorSpeed = 100;
            printf("Clockwise Speed: %d\n", motorSpeed);
        }
        else
        {
            motorSpeed -= 5;
            if(motorSpeed < 0)
                motorSpeed = 0;
            printf("Counter Clockwise Speed: %d\n", motorSpeed);
        }

        motor_set_speed(motorSpeed);
    }

    lastCLK = currentCLK;
}
