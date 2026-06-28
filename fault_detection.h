#ifndef FAULT_DETECTION_H
#define FAULT_DETECTION_H

#include "config.h"

// ─── Fault Flags ───────────────────────────────────────────────────
typedef struct {
    bool voltageSag;       // RMS voltage below VOLTAGE_SAG
    bool voltageSwell;     // RMS voltage above VOLTAGE_SWELL
    bool overcurrent;      // RMS current above CURRENT_MAX
    bool freqUndershoot;   // Frequency below FREQ_MIN
    bool freqOvershoot;    // Frequency above FREQ_MAX
    bool anyFault;         // OR of all flags — quick check
} FaultStatus;

extern FaultStatus faultStatus;

// Run after rms_calculate() and zero_crossing_get_frequency()
void fault_detection_run(float voltage, float current, float frequency);

// Clear all fault flags
void fault_detection_clear();

#endif // FAULT_DETECTION_H
