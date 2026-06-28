#ifndef ZERO_CROSSING_H
#define ZERO_CROSSING_H

#include "config.h"
#include <stdint.h>

extern float lineFrequency;

void zero_crossing_init();
void zero_crossing_update(int16_t* vSamples, uint16_t n);
float zero_crossing_get_frequency();

#endif // ZERO_CROSSING_H
