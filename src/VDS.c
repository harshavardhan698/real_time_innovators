#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/neutrino.h>

#include "../include/gpio.h"
#include "../include/led.h"
#include "../include/motor.h"
#include "../include/encoder.h"
#include "../include/ultrasonic.h"

#define KILL_SWITCH 15

pthread_t pwmThread;

void cleanup(int sig)
{
    pwmThreadRunning = 0;

    motor_stop();

    green_led_off();
    red_led_off();

    printf("SYSTEM SHUTDOWN\n");

    _exit(0);
}

int main()
{
    float distance;

    static int lastState = 1;

    // install a SIGINT handler so the process can clean up before exiting
    signal(SIGINT, cleanup);

    // bind this thread to CPU core 0 using the QNX ThreadCtl runmask API
    // this helps keep timing more deterministic on a real-time system
    ThreadCtl(_NTO_TCTL_RUNMASK, (void*)0x1);

    printf("=================================\n");
    printf("QNX SDV SAFETY SYSTEM\n");
    printf("=================================\n");

    gpio_init();

    led_init();

    motor_init();

    encoder_init();

    ultrasonic_init();

    gpio_set_input(KILL_SWITCH);

    // launch the background PWM thread that manages motor power
    pthread_create(&pwmThread,
                   NULL,
                   motor_pwm_thread,
                   NULL);

    // initial hardware state for startup
    green_led_on();
    red_led_off();

    // move the vehicle into forward drive and start at a safe speed
    printf("INITIAL DRIVE MODE\n");

    motor_forward();
    motor_set_speed(70);

    // give the system a few seconds to settle before enabling safety checks
    sleep(5);

    printf("ADAS ENABLED\n");

    while(1)
    {
        // update the motor speed based on the rotary encoder input
        encoder_task();

        // measure the distance to the nearest obstacle
        distance = get_distance();
        printf("Distance = %.2f cm\n", distance);

        // if something is too close, stop and wait for the path to clear
        if(distance > 0.5 && distance < 5)
        {
            printf("EMERGENCY BRAKE ACTIVATED\n");
            motor_stop();
            green_led_off();
            red_led_on();

            while(distance > 0.5 && distance < 5)
            {
                distance = get_distance();
                printf("Obstacle Distance = %.2f cm\n", distance);
                usleep(50000);
            }

            printf("PATH CLEAR - RESUMING\n");
            red_led_off();
            green_led_on();
            motor_forward();
        }

        // monitor the manual kill switch and stop the media player if pressed
        int currentState = gpio_read(KILL_SWITCH);

        if(currentState == 0 && lastState == 1)
        {
            printf("MEDIA PLAYER TERMINATED\n");
            system("slay media_player");
            usleep(300000);
        }

        lastState = currentState;
        usleep(10000);
    }

    return 0;
}
