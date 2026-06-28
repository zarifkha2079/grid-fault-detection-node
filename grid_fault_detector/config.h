#ifndef CONFIG_H
#define CONFIG_H

// ─── Pin Assignments ───────────────────────────────────────────────
#define VOLTAGE_PIN     A0      // ZMPT101B output
#define CURRENT_PIN     A1      // ACS712 output

// ─── ADC / Sampling ────────────────────────────────────────────────
#define ADC_RESOLUTION  1023.0f
#define VREF            5.0f        // Arduino Mega reference voltage (V)
#define SAMPLE_RATE_HZ  2000        // Samples per second (via TimerOne)
#define SAMPLES_PER_WINDOW 200      // Samples used per RMS calculation (100ms window)

// ─── Sensor Calibration ────────────────────────────────────────────
// ZMPT101B: adjust VOLT_SCALE after calibration against known voltage
#define VOLT_SCALE      233.0f      // Multiply RMS ADC value to get RMS voltage (V)
#define VOLT_OFFSET     512         // ADC midpoint (DC bias), tune during calibration

// ACS712 5A: sensitivity = 185 mV/A, midpoint = 2.5V = 512 ADC counts
#define ACS_SENSITIVITY 0.185f      // V per Amp
#define ACS_OFFSET      512         // ADC midpoint for zero current

// ─── Fault Thresholds ──────────────────────────────────────────────
#define VOLTAGE_NOM     9.0f        // Nominal RMS voltage (V) — 9V AC test supply
#define VOLTAGE_SAG     8.1f        // Undervoltage threshold (90% of nominal)
#define VOLTAGE_SWELL   9.9f        // Overvoltage threshold (110% of nominal)

#define CURRENT_MAX     0.5f        // Overcurrent threshold (A) — for low-current test load

#define FREQ_NOM        60.0f       // Nominal frequency (Hz)
#define FREQ_MIN        59.5f       // Frequency undershoot threshold
#define FREQ_MAX        60.5f       // Frequency overshoot threshold

// ─── LCD (optional) ────────────────────────────────────────────────
#define LCD_ENABLED     true
#define LCD_ADDR        0x27        // I2C address, check with I2C scanner if needed
#define LCD_COLS        16
#define LCD_ROWS        2

// ─── Serial ────────────────────────────────────────────────────────
#define SERIAL_BAUD     115200
#define SERIAL_INTERVAL_MS 500      // How often to print to Serial (ms)

#endif // CONFIG_H
