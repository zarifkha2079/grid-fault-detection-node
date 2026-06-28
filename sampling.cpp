#include "sampling.h"
#include <TimerOne.h>

// ─── Buffer Definitions ────────────────────────────────────────────
volatile int16_t voltageSamples[SAMPLES_PER_WINDOW];
volatile int16_t currentSamples[SAMPLES_PER_WINDOW];
volatile uint16_t sampleIndex = 0;
volatile bool bufferReady = false;

// ─── ISR ───────────────────────────────────────────────────────────
// Called at SAMPLE_RATE_HZ by TimerOne.
// Reads both ADC channels and stores raw counts.
// Sets bufferReady when SAMPLES_PER_WINDOW samples are collected.
void sampling_isr() {
    if (bufferReady) return;  // main loop hasn't consumed last buffer yet

    voltageSamples[sampleIndex] = (int16_t)analogRead(VOLTAGE_PIN) - VOLT_OFFSET;
    currentSamples[sampleIndex] = (int16_t)analogRead(CURRENT_PIN) - ACS_OFFSET;

    sampleIndex++;
    if (sampleIndex >= SAMPLES_PER_WINDOW) {
        sampleIndex = 0;
        bufferReady = true;
    }
}

// ─── Init ──────────────────────────────────────────────────────────
void sampling_init() {
    pinMode(VOLTAGE_PIN, INPUT);
    pinMode(CURRENT_PIN, INPUT);

    // TimerOne period in microseconds
    long periodUs = 1000000L / SAMPLE_RATE_HZ;
    Timer1.initialize(periodUs);
    Timer1.attachInterrupt(sampling_isr);
}
