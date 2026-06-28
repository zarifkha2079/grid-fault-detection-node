#ifndef SAMPLING_H
#define SAMPLING_H

#include <stdint.h>
#include "config.h"

// Sample buffers — filled by ISR
extern volatile int16_t voltageSamples[SAMPLES_PER_WINDOW];
extern volatile int16_t currentSamples[SAMPLES_PER_WINDOW];
extern volatile uint16_t sampleIndex;
extern volatile bool bufferReady;  // true when a full window is collected

// Call once in setup()
void sampling_init();

// ISR — called by TimerOne every (1/SAMPLE_RATE_HZ) seconds
void sampling_isr();

#endif // SAMPLING_H
