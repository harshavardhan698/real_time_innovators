#ifndef MOTOR_H
#define MOTOR_H

#include <pthread.h>

// Motor control abstractions for QNX.
// Uses POSIX threads and software PWM timing via usleep().

extern int motorSpeed;
extern int pwmThreadRunning;

void motor_init();

void motor_forward();

void motor_stop();

void motor_set_speed(int speed);

void* motor_pwm_thread(void *arg);

#endif
