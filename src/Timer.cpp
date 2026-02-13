#include "Timer.h"

Timer::Timer() : totalSeconds(0), remainingSeconds(0), lastUpdateTime(0), 
                 state(TimerState::IDLE), id(0), name("Custom") {
}

Timer::Timer(uint8_t timerId, const char* timerName, uint32_t durationSec) 
    : totalSeconds(durationSec), remainingSeconds(durationSec), 
      lastUpdateTime(0), state(TimerState::IDLE), id(timerId), name(timerName) {
}

void Timer::setTime(uint32_t hours, uint32_t minutes, uint32_t seconds) {
    totalSeconds = hours * 3600 + minutes * 60 + seconds;
    remainingSeconds = totalSeconds;
    state = TimerState::IDLE;
}

void Timer::start() {
    if (totalSeconds > 0) {
        state = TimerState::RUNNING;
        lastUpdateTime = millis();
    }
}

void Timer::pause() {
    if (state == TimerState::RUNNING) {
        state = TimerState::PAUSED;
    }
}

void Timer::resume() {
    if (state == TimerState::PAUSED) {
        state = TimerState::RUNNING;
        lastUpdateTime = millis();
    }
}

void Timer::stop() {
    state = TimerState::IDLE;
    remainingSeconds = totalSeconds;
}

void Timer::reset() {
    stop();
}

void Timer::update() {
    if (state != TimerState::RUNNING) {
        return;
    }
    
    uint32_t currentTime = millis();
    uint32_t elapsed = (currentTime - lastUpdateTime) / 1000;
    
    if (elapsed > 0) {
        if (elapsed >= remainingSeconds) {
            remainingSeconds = 0;
            state = TimerState::FINISHED;
        } else {
            remainingSeconds -= elapsed;
        }
        lastUpdateTime = currentTime;
    }
}

float Timer::getProgress() const {
    if (totalSeconds == 0) return 0.0f;
    return 1.0f - ((float)remainingSeconds / (float)totalSeconds);
}

uint8_t Timer::getProgressPercent() const {
    return (uint8_t)(getProgress() * 100.0f);
}

void Timer::getTimeString(char* buffer, size_t bufferSize) const {
    uint8_t h = getHours();
    uint8_t m = getMinutes();
    uint8_t s = getSeconds();
    
    if (shouldShowHours()) {
        snprintf(buffer, bufferSize, "%02d:%02d:%02d", h, m, s);
    } else {
        snprintf(buffer, bufferSize, "%02d:%02d", m, s);
    }
}
