#include <unity.h>
#include <stdio.h>
#include <string.h>

// Include Arduino mock first
#include "Arduino.h"

// Include source files directly for testing
#include "../../include/Config.h"
#include "../../include/Timer.h"
#include "../../src/Timer.cpp"

void setUp(void) {
}

void tearDown(void) {
}

// Test Timer default constructor
void test_timer_default_constructor(void) {
    Timer timer;
    TEST_ASSERT_EQUAL(0, timer.getTotalSeconds());
    TEST_ASSERT_EQUAL(0, timer.getRemainingSeconds());
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState());
}

// Test Timer parameterized constructor
void test_timer_parameterized_constructor(void) {
    Timer timer(1, "Test", 60);
    TEST_ASSERT_EQUAL(60, timer.getTotalSeconds());
    TEST_ASSERT_EQUAL(60, timer.getRemainingSeconds());
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState());
    TEST_ASSERT_EQUAL(1, timer.getId());
    TEST_ASSERT_EQUAL_STRING("Test", timer.getName());
}

// Test setTime method
void test_timer_set_time(void) {
    Timer timer;
    timer.setTime(1, 30, 45); // 1h 30m 45s
    TEST_ASSERT_EQUAL(5445, timer.getTotalSeconds()); // 3600 + 1800 + 45
    TEST_ASSERT_EQUAL(5445, timer.getRemainingSeconds());
}

// Test start method
void test_timer_start(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    TEST_ASSERT_EQUAL((int)TimerState::RUNNING, (int)timer.getState());
}

// Test start with zero time
void test_timer_start_zero_time(void) {
    Timer timer;
    timer.start();
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState()); // Should not start
}

// Test pause method
void test_timer_pause(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    timer.pause();
    TEST_ASSERT_EQUAL((int)TimerState::PAUSED, (int)timer.getState());
}

// Test resume method
void test_timer_resume(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    timer.pause();
    timer.resume();
    TEST_ASSERT_EQUAL((int)TimerState::RUNNING, (int)timer.getState());
}

// Test stop method
void test_timer_stop(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    timer.stop();
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState());
    TEST_ASSERT_EQUAL(60, timer.getRemainingSeconds()); // Should reset
}

// Test reset method
void test_timer_reset(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    timer.reset();
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState());
    TEST_ASSERT_EQUAL(60, timer.getRemainingSeconds());
}

// Test getProgress method
void test_timer_get_progress(void) {
    Timer timer(1, "Test", 100);
    timer.start();
    // Initially should be 0%
    TEST_ASSERT_EQUAL(0, timer.getProgressPercent());
}

// Test time formatting - MM:SS
void test_timer_format_mmss(void) {
    Timer timer(1, "Test", 185); // 3m 5s
    char buffer[10];
    timer.getTimeString(buffer, sizeof(buffer));
    TEST_ASSERT_EQUAL_STRING("03:05", buffer);
}

// Test time formatting - HH:MM:SS
void test_timer_format_hhmmss(void) {
    Timer timer(1, "Test", 3665); // 1h 1m 5s
    char buffer[10];
    timer.getTimeString(buffer, sizeof(buffer));
    TEST_ASSERT_EQUAL_STRING("01:01:05", buffer);
}

// Test getHours, getMinutes, getSeconds
void test_timer_get_time_components(void) {
    Timer timer(1, "Test", 3665); // 1h 1m 5s
    TEST_ASSERT_EQUAL(1, timer.getHours());
    TEST_ASSERT_EQUAL(1, timer.getMinutes());
    TEST_ASSERT_EQUAL(5, timer.getSeconds());
}

// Test shouldShowHours
void test_timer_should_show_hours(void) {
    Timer timer1(1, "Test", 59); // < 1h
    TEST_ASSERT_FALSE(timer1.shouldShowHours());
    
    Timer timer2(1, "Test", 3600); // 1h
    TEST_ASSERT_TRUE(timer2.shouldShowHours());
}

// Test isWarning
void test_timer_is_warning(void) {
    Timer timer(1, "Test", 10); // 10 seconds
    timer.start();
    TEST_ASSERT_TRUE(timer.isWarning()); // <= 10 seconds
}

// Test elapsed time calculation
void test_timer_elapsed(void) {
    Timer timer(1, "Test", 100);
    TEST_ASSERT_EQUAL(0, timer.getElapsedSeconds());
}

// Test progress calculation
void test_timer_progress_calculation(void) {
    Timer timer(1, "Test", 100);
    TEST_ASSERT_TRUE(timer.getProgress() < 0.01); // Near 0
    
    timer.setTime(0, 0, 50); // 50 seconds remaining of 100
    TEST_ASSERT_TRUE(timer.getProgress() > 0.48 && timer.getProgress() < 0.52); // Near 0.5
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    
    RUN_TEST(test_timer_default_constructor);
    RUN_TEST(test_timer_parameterized_constructor);
    RUN_TEST(test_timer_set_time);
    RUN_TEST(test_timer_start);
    RUN_TEST(test_timer_start_zero_time);
    RUN_TEST(test_timer_pause);
    RUN_TEST(test_timer_resume);
    RUN_TEST(test_timer_stop);
    RUN_TEST(test_timer_reset);
    RUN_TEST(test_timer_get_progress);
    RUN_TEST(test_timer_format_mmss);
    RUN_TEST(test_timer_format_hhmmss);
    RUN_TEST(test_timer_get_time_components);
    RUN_TEST(test_timer_should_show_hours);
    RUN_TEST(test_timer_is_warning);
    RUN_TEST(test_timer_elapsed);
    RUN_TEST(test_timer_progress_calculation);
    
    UNITY_END();
    
    return 0;
}
