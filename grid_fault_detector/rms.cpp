#include "rms.h"
#include <math.h>

float rmsVoltage = 0.0f;
float rmsCurrent = 0.0f;

// ─── rms_calculate ─────────────────────────────────────────────────
// DC offset is already removed by sampling_isr (subtracts midpoint).
// Steps:
//   1. Square each sample
//   2. Sum squares
//   3. Divide by n (mean of squares)
//   4. Square root (root mean square)
//   5. Scale by calibration constant to get real-world units
void rms_calculate(int16_t* vSamples, int16_t* iSamples, uint16_t n) {
    if (n == 0) return;

    float vSumSq = 0.0f;
    float iSumSq = 0.0f;

    for (uint16_t i = 0; i < n; i++) {
        float v = (float)vSamples[i];
        float c = (float)iSamples[i];
        vSumSq += v * v;
        iSumSq += c * c;
    }

    // Raw ADC RMS values
    float vRaw = sqrtf(vSumSq / n);
    float iRaw = sqrtf(iSumSq / n);

    // Convert to real units using calibration constants
    // VOLT_SCALE: empirically determined ratio of true RMS voltage to ADC RMS
    rmsVoltage = vRaw * (VREF / ADC_RESOLUTION) * VOLT_SCALE;

    // ACS712: each ADC step = VREF/ADC_RESOLUTION volts, divide by sensitivity
    rmsCurrent = iRaw * (VREF / ADC_RESOLUTION) / ACS_SENSITIVITY;
}
