#ifndef ENCODER_H
#define ENCODER_H

// Rotary encoder support for QNX-based control loops.
// This interface reads GPIO inputs and adjusts motor speed.

void encoder_init();

void encoder_task();

#endif
