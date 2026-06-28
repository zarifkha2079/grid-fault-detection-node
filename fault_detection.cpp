#include "fault_detection.h"

FaultStatus faultStatus = {false, false, false, false, false, false};

// ─── fault_detection_run ───────────────────────────────────────────
// Compares live readings against thresholds defined in config.h.
// Updates faultStatus flags. Call every time new RMS/freq values
// are available (every SAMPLES_PER_WINDOW / SAMPLE_RATE_HZ seconds).
void fault_detection_run(float voltage, float current, float frequency) {
    faultStatus.voltageSag      = (voltage   < VOLTAGE_SAG);
    faultStatus.voltageSwell    = (voltage   > VOLTAGE_SWELL);
    faultStatus.overcurrent     = (current   > CURRENT_MAX);
    faultStatus.freqUndershoot  = (frequency < FREQ_MIN);
    faultStatus.freqOvershoot   = (frequency > FREQ_MAX);

    faultStatus.anyFault = (
        faultStatus.voltageSag     ||
        faultStatus.voltageSwell   ||
        faultStatus.overcurrent    ||
        faultStatus.freqUndershoot ||
        faultStatus.freqOvershoot
    );
}

// ─── fault_detection_clear ─────────────────────────────────────────
void fault_detection_clear() {
    faultStatus = {false, false, false, false, false, false};
}
