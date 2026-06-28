// ===================================================================
// Grid Fault Detection Node
// Arduino Mega 2560
// Sensors: ZMPT101B (voltage), ACS712 5A (current)
// ===================================================================

#include "config.h"
#include "sampling.h"
#include "rms.h"
#include "zero_crossing.h"
#include "fault_detection.h"
#include "display.h"
#include "serial_output.h"

// ─── Local copy of ISR buffers (copied atomically) ─────────────────
static int16_t vBuf[SAMPLES_PER_WINDOW];
static int16_t iBuf[SAMPLES_PER_WINDOW];

// ===================================================================
void setup() {
    serial_output_init();       // Start serial first for debug output
    sampling_init();            // Start TimerOne ISR
    zero_crossing_init();       // Attach zero-crossing interrupt
    display_init();             // Init LCD (no-op if LCD_ENABLED = false)

    Serial.println("# Grid Fault Node ready.");
}

// ===================================================================
void loop() {
    // ── 1. Wait for a full sample window from the ISR ──────────────
    if (!bufferReady) return;

    // ── 2. Atomically copy ISR buffers so ISR can resume ───────────
    noInterrupts();
    memcpy(vBuf, (const void*)voltageSamples, sizeof(vBuf));
    memcpy(iBuf, (const void*)currentSamples, sizeof(iBuf));
    bufferReady = false;
    interrupts();

    // ── 3. Compute RMS voltage and current ─────────────────────────
    rms_calculate(vBuf, iBuf, SAMPLES_PER_WINDOW);

    // ── 4. Measure line frequency from voltage samples ─────────────
    zero_crossing_update(vBuf, SAMPLES_PER_WINDOW);
    float freq = zero_crossing_get_frequency();

    // ── 5. Run fault detection ─────────────────────────────────────
    fault_detection_run(rmsVoltage, rmsCurrent, freq);

    // ── 6. Output results ──────────────────────────────────────────
    serial_output_update(rmsVoltage, rmsCurrent, freq, faultStatus);
    display_update(rmsVoltage, rmsCurrent, freq, faultStatus);
}
