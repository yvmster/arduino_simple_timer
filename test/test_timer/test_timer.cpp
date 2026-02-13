// Test for Timer class - includes Arduino mock and Timer implementation
#include <unity.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// Minimal Arduino types and functions
#define HIGH 1
#define LOW 0

static unsigned long mockMillis = 0;
static uint8_t eepromData[256];

extern "C" {
    unsigned long millis() { return mockMillis; }
    void delay(unsigned long ms) { mockMillis += ms; }
    int digitalRead(uint8_t) { return HIGH; }
    void digitalWrite(uint8_t, uint8_t) {}
    void pinMode(uint8_t, uint8_t) {}
    int analogRead(uint8_t) { return 512; }
    void tone(uint8_t, unsigned int, unsigned long) {}
    void noTone(uint8_t) {}
    uint8_t EEPROM_read(int idx) { return idx >= 0 && idx < 256 ? eepromData[idx] : 0; }
    void EEPROM_write(int idx, uint8_t val) { if (idx >= 0 && idx < 256) eepromData[idx] = val; }
}

// TimerState enum
enum class TimerState {
    IDLE,
    RUNNING,
    PAUSED,
    FINISHED
};

// Simple Timer implementation for testing
class Timer {
private:
    uint32_t totalSeconds;
    uint32_t remainingSeconds;
    uint32_t lastUpdateTime;
    TimerState state;
    uint8_t id;
    const char* name;

public:
    Timer() : totalSeconds(0), remainingSeconds(0), lastUpdateTime(0),
              state(TimerState::IDLE), id(0), name("Custom") {}

    Timer(uint8_t timerId, const char* timerName, uint32_t durationSec)
        : totalSeconds(durationSec), remainingSeconds(durationSec),
          lastUpdateTime(0), state(TimerState::IDLE), id(timerId), name(timerName) {}

    void setTime(uint32_t hours, uint32_t minutes, uint32_t seconds) {
        totalSeconds = hours * 3600 + minutes * 60 + seconds;
        remainingSeconds = totalSeconds;
        state = TimerState::IDLE;
    }

    void start() {
        if (totalSeconds > 0) {
            state = TimerState::RUNNING;
            lastUpdateTime = millis();
        }
    }

    void pause() {
        if (state == TimerState::RUNNING) {
            state = TimerState::PAUSED;
        }
    }

    void resume() {
        if (state == TimerState::PAUSED) {
            state = TimerState::RUNNING;
            lastUpdateTime = millis();
        }
    }

    void stop() {
        state = TimerState::IDLE;
        remainingSeconds = totalSeconds;
    }

    void reset() {
        stop();
    }

    TimerState getState() const { return state; }
    uint32_t getTotalSeconds() const { return totalSeconds; }
    uint32_t getRemainingSeconds() const { return remainingSeconds; }
    uint8_t getId() const { return id; }
    const char* getName() const { return name; }

    uint8_t getProgressPercent() const {
        if (totalSeconds == 0) return 0;
        return (uint8_t)(((totalSeconds - remainingSeconds) * 100) / totalSeconds);
    }

    void getTimeString(char* buffer, size_t bufferSize) const {
        uint8_t h = remainingSeconds / 3600;
        uint8_t m = (remainingSeconds % 3600) / 60;
        uint8_t s = remainingSeconds % 60;
        if (totalSeconds >= 3600) {
            snprintf(buffer, bufferSize, "%02d:%02d:%02d", h, m, s);
        } else {
            snprintf(buffer, bufferSize, "%02d:%02d", m, s);
        }
    }
};

void setUp(void) {
    mockMillis = 0;
}

void tearDown(void) {
}

void test_timer_constructor(void) {
    Timer timer;
    TEST_ASSERT_EQUAL(0, timer.getTotalSeconds());
    TEST_ASSERT_EQUAL(0, timer.getRemainingSeconds());
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState());
}

void test_timer_parameterized_constructor(void) {
    Timer timer(1, "Test", 60);
    TEST_ASSERT_EQUAL(60, timer.getTotalSeconds());
    TEST_ASSERT_EQUAL(60, timer.getRemainingSeconds());
    TEST_ASSERT_EQUAL_STRING("Test", timer.getName());
}

void test_timer_set_time(void) {
    Timer timer;
    timer.setTime(0, 5, 30);
    TEST_ASSERT_EQUAL(330, timer.getTotalSeconds());
}

void test_timer_start_stop(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    TEST_ASSERT_EQUAL((int)TimerState::RUNNING, (int)timer.getState());
    timer.stop();
    TEST_ASSERT_EQUAL((int)TimerState::IDLE, (int)timer.getState());
}

void test_timer_pause_resume(void) {
    Timer timer(1, "Test", 60);
    timer.start();
    timer.pause();
    TEST_ASSERT_EQUAL((int)TimerState::PAUSED, (int)timer.getState());
    timer.resume();
    TEST_ASSERT_EQUAL((int)TimerState::RUNNING, (int)timer.getState());
}

void test_timer_format_mmss(void) {
    Timer timer(1, "Test", 185);
    char buf[10];
    timer.getTimeString(buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("03:05", buf);
}

void test_timer_format_hhmmss(void) {
    Timer timer(1, "Test", 3665);
    char buf[10];
    timer.getTimeString(buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("01:01:05", buf);
}

void test_timer_progress(void) {
    Timer timer(1, "Test", 100);
    TEST_ASSERT_EQUAL(0, timer.getProgressPercent());
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_timer_constructor);
    RUN_TEST(test_timer_parameterized_constructor);
    RUN_TEST(test_timer_set_time);
    RUN_TEST(test_timer_start_stop);
    RUN_TEST(test_timer_pause_resume);
    RUN_TEST(test_timer_format_mmss);
    RUN_TEST(test_timer_format_hhmmss);
    RUN_TEST(test_timer_progress);
    return UNITY_END();
}
