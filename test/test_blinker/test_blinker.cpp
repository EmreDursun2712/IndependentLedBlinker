#include <unity.h>

#include "Blinker.h"

// These tests run natively (on the CI runner / your PC) with a *fake* clock:
// we simply pass timestamps to update() instead of calling millis(). This is
// why the timing logic was kept free of any Arduino dependency.

void setUp(void) {}
void tearDown(void) {}

void test_starts_off_by_default(void) {
    Blinker b(5, 1000, 750);
    b.begin(0);
    TEST_ASSERT_FALSE(b.isOn());
}

void test_turns_on_after_off_time(void) {
    Blinker b(5, 1000, 750);  // starts OFF -> waits offTime (750)
    b.begin(0);

    TEST_ASSERT_FALSE(b.update(749));  // one tick early: no change
    TEST_ASSERT_FALSE(b.isOn());

    TEST_ASSERT_TRUE(b.update(750));   // boundary: flips ON
    TEST_ASSERT_TRUE(b.isOn());
}

void test_turns_off_after_on_time(void) {
    Blinker b(5, 1000, 750);
    b.begin(0);
    b.update(750);  // now ON at t=750

    TEST_ASSERT_FALSE(b.update(750 + 999));  // still within onTime
    TEST_ASSERT_TRUE(b.update(750 + 1000));  // flips OFF
    TEST_ASSERT_FALSE(b.isOn());
}

void test_update_reports_change_only_on_transition(void) {
    Blinker b(5, 1000, 750);
    b.begin(0);
    TEST_ASSERT_TRUE(b.update(750));    // transition -> true
    TEST_ASSERT_FALSE(b.update(800));   // same state -> false
    TEST_ASSERT_FALSE(b.update(1000));  // same state -> false
}

void test_leds_run_independently(void) {
    Blinker fast(6, 500, 250);
    Blinker slow(7, 1500, 1250);
    fast.begin(0);
    slow.begin(0);

    // At t=250 the fast LED has finished its OFF window and flips ON,
    // while the slow LED is still inside its first (1250 ms) OFF window.
    TEST_ASSERT_TRUE(fast.update(250));
    TEST_ASSERT_FALSE(slow.update(250));
    TEST_ASSERT_TRUE(fast.isOn());
    TEST_ASSERT_FALSE(slow.isOn());
}

void test_survives_millis_rollover(void) {
    Blinker b(5, 1000, 750);
    const uint32_t nearMax = 0xFFFFFFFFu - 100u;  // 100 ms before wrap
    b.begin(nearMax);

    const uint32_t afterWrap = nearMax + 750u;  // wraps past zero
    TEST_ASSERT_TRUE(b.update(afterWrap));      // still flips exactly on time
    TEST_ASSERT_TRUE(b.isOn());
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_starts_off_by_default);
    RUN_TEST(test_turns_on_after_off_time);
    RUN_TEST(test_turns_off_after_on_time);
    RUN_TEST(test_update_reports_change_only_on_transition);
    RUN_TEST(test_leds_run_independently);
    RUN_TEST(test_survives_millis_rollover);
    return UNITY_END();
}
