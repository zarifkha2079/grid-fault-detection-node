#include "zero_crossing.h"
#include <Arduino.h>

// ─── Config ────────────────────────────────────────────────────────
// Connect the ZMPT101B digital comparator output (or a comparator circuit)
// to this pin. Triggers on rising edge = positive zero crossing.
#define ZC_PIN  2   // INT0 on Mega (must be a hardware interrupt pin)

// ─── State ─────────────────────────────────────────────────────────
float lineFrequency = FREQ_NOM;   // default to nominal until measured

static volatile unsigned long lastCrossingUs = 0;
static volatile unsigned long periodUs       = 0;

// ─── ISR ───────────────────────────────────────────────────────────
// Fires on every rising zero-crossing edge.
// Measures microseconds between crossings = one full AC period.
static void zc_isr() {
    unsigned long now = micros();
    if (lastCrossingUs != 0) {
        periodUs = now - lastCrossingUs;
    }
    lastCrossingUs = now;
}

// ─── Init ──────────────────────────────────────────────────────────
void zero_crossing_init() {
    pinMode(ZC_PIN, INPUT);
    attachInterrupt(digitalPinToInterrupt(ZC_PIN), zc_isr, RISING);
}

// ─── Frequency Getter ──────────────────────────────────────────────
float zero_crossing_get_frequency() {
    noInterrupts();
    unsigned long p = periodUs;
    interrupts();

    if (p == 0) return FREQ_NOM;  // not measured yet

    lineFrequency = 1000000.0f / (float)p;
    return lineFrequency;
}
