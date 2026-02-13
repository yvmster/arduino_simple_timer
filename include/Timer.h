#ifndef TIMER_H
#define TIMER_H

#include "Config.h"

class Timer {
private:
    uint32_t totalSeconds;
    uint32_t remainingSeconds;
    uint32_t lastUpdateTime;
    TimerState state;
    uint8_t id;
    const char* name;
    
public:
    Timer();
    Timer(uint8_t timerId, const char* timerName, uint32_t durationSec);
    
    // Control
    void start();
    void pause();
    void resume();
    void stop();
    void reset();
    void setTime(uint32_t hours, uint32_t minutes, uint32_t seconds);
    
    // Update
    void update();
    
    // Getters
    TimerState getState() const { return state; }
    uint32_t getRemainingSeconds() const { return remainingSeconds; }
    uint32_t getTotalSeconds() const { return totalSeconds; }
    uint32_t getElapsedSeconds() const { return totalSeconds - remainingSeconds; }
    uint8_t getId() const { return id; }
    const char* getName() const { return name; }
    
    // Progress
    float getProgress() const;
    uint8_t getProgressPercent() const;
    bool isWarning() const { return remainingSeconds <= WARNING_TIME_SEC && state == TimerState::RUNNING; }
    bool isFinished() const { return remainingSeconds == 0 && state == TimerState::RUNNING; }
    
    // Format helpers
    void getTimeString(char* buffer, size_t bufferSize) const;
    uint8_t getHours() const { return remainingSeconds / 3600; }
    uint8_t getMinutes() const { return (remainingSeconds % 3600) / 60; }
    uint8_t getSeconds() const { return remainingSeconds % 60; }
    
    // Check if auto-format should show hours
    bool shouldShowHours() const { return totalSeconds >= 3600; }
};

#endif // TIMER_H
