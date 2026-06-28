#include "serial_output.h"
#include <Arduino.h>

static unsigned long lastPrintMs = 0;

void serial_output_init() {
    Serial.begin(SERIAL_BAUD);
}

// ─── serial_output_update ──────────────────────────────────────────
// Prints one JSON line per SERIAL_INTERVAL_MS so the Python bridge
// can forward it to the HTML dashboard over WebSocket.
void serial_output_update(float voltage, float current, float frequency, FaultStatus& faults) {
    unsigned long now = millis();
    if (now - lastPrintMs < SERIAL_INTERVAL_MS) return;
    lastPrintMs = now;

    Serial.print(F("{"));
    Serial.print(F("\"t\":"  ));  Serial.print(now);
    Serial.print(F(",\"v\":"  )); Serial.print(voltage,   2);
    Serial.print(F(",\"i\":"  )); Serial.print(current,   3);
    Serial.print(F(",\"freq\":")); Serial.print(frequency, 3);
    Serial.print(F(",\"sag\":"  )); Serial.print(faults.voltageSag    ? F("true") : F("false"));
    Serial.print(F(",\"swell\":")); Serial.print(faults.voltageSwell  ? F("true") : F("false"));
    Serial.print(F(",\"oc\":"   )); Serial.print(faults.overcurrent   ? F("true") : F("false"));
    Serial.print(F(",\"fu\":"   )); Serial.print(faults.freqUndershoot? F("true") : F("false"));
    Serial.print(F(",\"fo\":"   )); Serial.print(faults.freqOvershoot ? F("true") : F("false"));
    Serial.print(F(",\"fault\":")); Serial.print(faults.anyFault      ? F("true") : F("false"));
    Serial.println(F("}"));
}
