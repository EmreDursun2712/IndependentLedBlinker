#include <Arduino.h>

#include "Blinker.h"

// -----------------------------------------------------------------------------
// Configuration — the whole behaviour of the program lives in this one table.
// Adding a fourth LED is a single line here; no logic has to change.
//
//        pin   ON (ms)   OFF (ms)
// -----------------------------------------------------------------------------
Blinker leds[] = {
    Blinker(5, 1000, 750),   // LED1
    Blinker(6,  500, 250),   // LED2
    Blinker(7, 1500, 1250),  // LED3
};
constexpr size_t kLedCount = sizeof(leds) / sizeof(leds[0]);

void setup() {
    const uint32_t now = millis();
    for (size_t i = 0; i < kLedCount; ++i) {
        pinMode(leds[i].pin(), OUTPUT);
        leds[i].begin(now);
        digitalWrite(leds[i].pin(), leds[i].isOn() ? HIGH : LOW);
    }
}

void loop() {
    // Single, non-blocking pass over every LED. No delay() anywhere, so each
    // LED is serviced on its own schedule without waiting for the others.
    const uint32_t now = millis();
    for (size_t i = 0; i < kLedCount; ++i) {
        if (leds[i].update(now)) {
            digitalWrite(leds[i].pin(), leds[i].isOn() ? HIGH : LOW);
        }
    }
}
