#ifndef ZERO_CROSSING_H
#define ZERO_CROSSING_H

#include "config.h"

extern float lineFrequency;  // in Hz, updated each cycle

// Call once in setup() — attaches interrupt to voltage zero-crossing pin
// Uses digital interrupt pin (default: pin 2 on Mega)
void zero_crossing_init();

// Returns the most recently measured line frequency
float zero_crossing_get_frequency();

#endif // ZERO_CROSSING_H
