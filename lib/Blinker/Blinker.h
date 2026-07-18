#pragma once

#include <stdint.h>

/**
 * Blinker — a rollover-safe, non-blocking blink state machine.
 *
 * The class contains ONLY timing logic. It never touches the Arduino API,
 * so it compiles on a host PC and can be unit-tested with a fake clock.
 * The caller decides how to drive the physical output based on isOn().
 *
 * Usage on Arduino:
 *     Blinker led(5, 1000, 750);   // pin 5, 1000 ms ON, 750 ms OFF
 *     led.begin(millis());
 *     ...
 *     if (led.update(millis()))    // returns true only when the level flips
 *         digitalWrite(led.pin(), led.isOn() ? HIGH : LOW);
 */
class Blinker {
public:
    /**
     * @param pin      Output pin this blinker drives.
     * @param onTime   Duration (ms) the output stays ON.
     * @param offTime  Duration (ms) the output stays OFF.
     * @param startOn  Initial output level (default: OFF).
     */
    Blinker(uint8_t pin, uint32_t onTime, uint32_t offTime, bool startOn = false);

    /** Anchor the internal timer to the current time (call once at start). */
    void begin(uint32_t nowMs);

    /**
     * Advance the state machine to @p nowMs.
     * @return true if the output level changed on this call, false otherwise.
     */
    bool update(uint32_t nowMs);

    bool    isOn() const { return on_; }
    uint8_t pin()  const { return pin_; }

private:
    uint8_t  pin_;
    uint32_t onTime_;
    uint32_t offTime_;
    bool     on_;
    uint32_t lastToggle_;
};
