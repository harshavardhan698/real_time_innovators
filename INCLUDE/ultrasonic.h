#ifndef ULTRASONIC_H
#define ULTRASONIC_H

// Ultrasonic sensor interface for QNX.
// Uses GPIO trigger/echo pin timing and ClockCycles() measurement.

void ultrasonic_init();

float get_distance();

#endif
