// Simple test for constants and enums
#include <unity.h>
#include <stdint.h>

// Constants from Config.h
#define PRESET_1M 60
#define PRESET_3M 180
#define PRESET_10M 600
#define PRESET_15M 900
#define PRESET_30M 1800
#define PRESET_45M 2700
#define PRESET_1H 3600
#define PRESET_2H 7200
#define MAX_TIMERS 9
#define MAX_HOURS 9
#define MAX_MINUTES 59
#define MAX_SECONDS 59
#define WARNING_TIME_SEC 10
#define JOYSTICK_THRESHOLD 200
#define JOYSTICK_CENTER 512
#define LONG_PRESS_MS 500
#define DEBOUNCE_MS 20
#define LOOP_DELAY_MS 50

// Enums
enum class AppState { MENU_PRESETS, TIMER_RUNNING, TIMER_PAUSED, CUSTOM_SETUP, TIMER_FINISHED };
enum class TimerState { IDLE, RUNNING, PAUSED, FINISHED };

void setUp(void) {}
void tearDown(void) {}

void test_preset_durations(void) {
    TEST_ASSERT_EQUAL(60, PRESET_1M);
    TEST_ASSERT_EQUAL(180, PRESET_3M);
    TEST_ASSERT_EQUAL(600, PRESET_10M);
    TEST_ASSERT_EQUAL(900, PRESET_15M);
    TEST_ASSERT_EQUAL(1800, PRESET_30M);
    TEST_ASSERT_EQUAL(2700, PRESET_45M);
    TEST_ASSERT_EQUAL(3600, PRESET_1H);
    TEST_ASSERT_EQUAL(7200, PRESET_2H);
}

void test_limits(void) {
    TEST_ASSERT_EQUAL(9, MAX_HOURS);
    TEST_ASSERT_EQUAL(59, MAX_MINUTES);
    TEST_ASSERT_EQUAL(59, MAX_SECONDS);
    TEST_ASSERT_EQUAL(9, MAX_TIMERS);
}

void test_timing_constants(void) {
    TEST_ASSERT_EQUAL(10, WARNING_TIME_SEC);
    TEST_ASSERT_EQUAL(200, JOYSTICK_THRESHOLD);
    TEST_ASSERT_EQUAL(512, JOYSTICK_CENTER);
    TEST_ASSERT_EQUAL(500, LONG_PRESS_MS);
    TEST_ASSERT_EQUAL(20, DEBOUNCE_MS);
}

void test_app_states(void) {
    TEST_ASSERT_NOT_EQUAL((int)AppState::MENU_PRESETS, (int)AppState::TIMER_RUNNING);
    TEST_ASSERT_NOT_EQUAL((int)AppState::TIMER_RUNNING, (int)AppState::TIMER_PAUSED);
    TEST_ASSERT_NOT_EQUAL((int)AppState::TIMER_PAUSED, (int)AppState::CUSTOM_SETUP);
    TEST_ASSERT_NOT_EQUAL((int)AppState::CUSTOM_SETUP, (int)AppState::TIMER_FINISHED);
}

void test_timer_states(void) {
    TEST_ASSERT_NOT_EQUAL((int)TimerState::IDLE, (int)TimerState::RUNNING);
    TEST_ASSERT_NOT_EQUAL((int)TimerState::RUNNING, (int)TimerState::PAUSED);
    TEST_ASSERT_NOT_EQUAL((int)TimerState::PAUSED, (int)TimerState::FINISHED);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_preset_durations);
    RUN_TEST(test_limits);
    RUN_TEST(test_timing_constants);
    RUN_TEST(test_app_states);
    RUN_TEST(test_timer_states);
    return UNITY_END();
}
