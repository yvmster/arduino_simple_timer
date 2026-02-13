#ifndef TIMER_MANAGER_H
#define TIMER_MANAGER_H

#include "Config.h"
#include "Timer.h"
#include "Input.h"
#include "Display.h"
#include "Sound.h"

class TimerManager {
private:
    Timer* currentTimer;
    Input* input;
    Display* display;
    Sound* sound;
    
    AppState appState;
    uint8_t selectedPreset;
    
    // Custom timer setup
    uint8_t customHours;
    uint8_t customMinutes;
    uint8_t customSeconds;
    uint8_t customSelectedField;
    
    // Screen refresh control
    uint32_t lastScreenUpdate;
    uint32_t lastTickSound;
    bool isBlinking;
    
    // Preset durations
    static const uint32_t PRESET_DURATIONS[MAX_TIMERS];
    
public:
    TimerManager();
    ~TimerManager();
    
    void begin();
    void update();
    
private:
    // State handlers
    void handleMenuState();
    void handleTimerRunningState();
    void handleTimerPausedState();
    void handleCustomSetupState();
    void handleFinishedState();
    
    // Helper methods
    void startTimer(uint8_t presetIndex);
    void startCustomTimer();
    void pauseTimer();
    void resumeTimer();
    void resetTimer();
    void returnToMenu();
    
    // Custom setup helpers
    void incrementField();
    void decrementField();
    void nextField();
    void prevField();
};

#endif // TIMER_MANAGER_H
