#include <stdio.h>
#include <unistd.h>

#include "../include/gpio.h"
#include "../include/motor.h"

#define IN1 5
#define IN2 6
#define IN3 20
#define IN4 21

#define ENA 12
#define ENB 13

int motorSpeed = 60;

int pwmThreadRunning = 1;

// this module uses POSIX threads and usleep() for software PWM
// the same APIs are available in QNX's POSIX-compatible runtime
void motor_init()
{
    // configure the H-bridge pins for both motors
    gpio_set_output(IN1);
    gpio_set_output(IN2);
    gpio_set_output(IN3);
    gpio_set_output(IN4);

    // enable the PWM control pins
    gpio_set_output(ENA);
    gpio_set_output(ENB);

    // start in a safe, stopped state
    motor_stop();
}

void motor_forward()
{
    /*
     * LEFT MOTOR
     */
    gpio_write(IN1, 1);
    gpio_write(IN2, 0);

    /*
     * RIGHT MOTOR
     */
    gpio_write(IN3, 1);
    gpio_write(IN4, 0);
}

void motor_stop()
{
    // stop all direction lines so the motors cease turning
    gpio_write(IN1, 0);
    gpio_write(IN2, 0);
    gpio_write(IN3, 0);
    gpio_write(IN4, 0);

    // shut off PWM output to remove motor drive entirely
    gpio_write(ENA, 0);
    gpio_write(ENB, 0);
}

void motor_set_speed(int speed)
{
    if(speed < 0)
        speed = 0;

    if(speed > 100)
        speed = 100;

    motorSpeed = speed;
    printf("Motor Speed = %d%%\n", motorSpeed);
}

void* motor_pwm_thread(void *arg)
{
    int onTime;
    int offTime;

    while(pwmThreadRunning)
    {
        /*
         * PWM calculations
         */
        onTime = motorSpeed * 100;

        offTime = (100 - motorSpeed) * 100;

        /*
         * PWM ON
         */
        gpio_write(ENA, 1);
        gpio_write(ENB, 1);

        usleep(onTime);

        /*
         * PWM OFF
         */
        gpio_write(ENA, 0);
        gpio_write(ENB, 0);

        usleep(offTime);
    }

    /*
     * Ensure motor OFF after thread exit
     */
    gpio_write(ENA, 0);
    gpio_write(ENB, 0);

    return NULL;
}
