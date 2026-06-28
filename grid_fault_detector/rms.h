#ifndef RMS_H
#define RMS_H

#include "config.h"
#include <stdint.h>

// Results of the last RMS calculation
extern float rmsVoltage;   // in Volts
extern float rmsCurrent;   // in Amps

// Pass in the completed sample buffers (copied from ISR buffers)
// n = number of samples in each buffer
void rms_calculate(int16_t* vSamples, int16_t* iSamples, uint16_t n);

#endif // RMS_H
