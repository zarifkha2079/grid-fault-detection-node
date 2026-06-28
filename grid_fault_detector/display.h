#ifndef DISPLAY_H
#define DISPLAY_H

#include "config.h"
#include "fault_detection.h"

// Call once in setup() if LCD_ENABLED
void display_init();

// Call in main loop to refresh LCD with latest readings
void display_update(float voltage, float current, float frequency, FaultStatus& faults);

#endif // DISPLAY_H
