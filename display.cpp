#include "display.h"

#if LCD_ENABLED
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

void display_init() {
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Grid Fault Node");
    lcd.setCursor(0, 1);
    lcd.print("Initializing...");
    delay(1500);
    lcd.clear();
}

// ─── display_update ────────────────────────────────────────────────
// Row 0: voltage and frequency
// Row 1: current and fault status
void display_update(float voltage, float current, float frequency, FaultStatus& faults) {
    lcd.setCursor(0, 0);
    lcd.print("V:");
    lcd.print(voltage, 1);
    lcd.print("V ");
    lcd.print(frequency, 1);
    lcd.print("Hz  ");

    lcd.setCursor(0, 1);
    lcd.print("I:");
    lcd.print(current, 2);
    lcd.print("A ");

    if (faults.anyFault) {
        // Show the first active fault code
        if (faults.voltageSag)      lcd.print("SAG  ");
        else if (faults.voltageSwell) lcd.print("SWEL ");
        else if (faults.overcurrent)  lcd.print("OC   ");
        else if (faults.freqUndershoot || faults.freqOvershoot) lcd.print("FREQ ");
    } else {
        lcd.print("OK   ");
    }
}

#else

// Stubs when LCD is disabled
void display_init() {}
void display_update(float, float, float, FaultStatus&) {}

#endif // LCD_ENABLED
