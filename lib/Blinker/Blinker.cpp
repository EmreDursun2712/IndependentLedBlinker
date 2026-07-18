#include "Blinker.h"

Blinker::Blinker(uint8_t pin, uint32_t onTime, uint32_t offTime, bool startOn)
    : pin_(pin), onTime_(onTime), offTime_(offTime), on_(startOn), lastToggle_(0) {}

void Blinker::begin(uint32_t nowMs) {
    lastToggle_ = nowMs;
}

bool Blinker::update(uint32_t nowMs) {
    const uint32_t interval = on_ ? onTime_ : offTime_;

    // Unsigned subtraction stays correct even when millis() rolls over
    // (~49.7 days), so no special-casing is needed for the wrap-around.
    if (nowMs - lastToggle_ >= interval) {
        on_         = !on_;
        lastToggle_ = nowMs;
        return true;
    }
    return false;
}
