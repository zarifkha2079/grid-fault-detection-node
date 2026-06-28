#include "zero_crossing.h"
#include <Arduino.h>

float lineFrequency = FREQ_NOM;

void zero_crossing_init() {
    // No hardware pin needed — frequency is measured from analog samples
}

// Count positive-going zero crossings in the voltage buffer to derive frequency.
// Called from the main loop after each sample window is collected.
void zero_crossing_update(int16_t* vSamples, uint16_t n) {
    uint16_t crossings = 0;
    for (uint16_t i = 1; i < n; i++) {
        if (vSamples[i - 1] < 0 && vSamples[i] >= 0) {
            crossings++;
        }
    }

    if (crossings > 0) {
        float windowSec = (float)n / (float)SAMPLE_RATE_HZ;
        lineFrequency = (float)crossings / windowSec;
    }
}

float zero_crossing_get_frequency() {
    return lineFrequency;
}
