#ifndef SERIAL_OUTPUT_H
#define SERIAL_OUTPUT_H

#include "config.h"
#include "fault_detection.h"

// Call once in setup()
void serial_output_init();

// Call in main loop — internally rate-limits to SERIAL_INTERVAL_MS
void serial_output_update(float voltage, float current, float frequency, FaultStatus& faults);

#endif // SERIAL_OUTPUT_H
