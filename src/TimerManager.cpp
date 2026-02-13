#include "TimerManager.h"

const uint32_t TimerManager::PRESET_DURATIONS[MAX_TIMERS] = {
    PRESET_1M,
    PRESET_3M,
    PRESET_10M,
    PRESET_15M,
    PRESET_30M,
    PRESET_45M,
    PRESET_1H,
    PRESET_2H,
    0  // Custom - set separately
};

TimerManager::TimerManager() 
    : currentTimer(nullptr), input(nullptr), display(nullptr), sound(nullptr),
      appState(AppState::MENU_PRESETS), selectedPreset(0),
      customHours(0), customMinutes(5), customSeconds(0), customSelectedField(1),
      lastScreenUpdate(0), lastTickSound(0), isBlinking(false) {
}

TimerManager::~TimerManager() {
    delete currentTimer;
    delete input;
    delete display;
    delete sound;
}

void TimerManager::begin() {
    DEBUG_BEGIN(9600);
    DEBUG_PRINTLN("TimerManager starting...");
    
    // Initialize components
    input = new Input();
    input->begin();
    
    display = new Display();
    display->begin();
    
    sound = new Sound();
    sound->begin();
    
    currentTimer = new Timer();
    
    // Initial screen draw
    display->drawMenuScreen(selectedPreset, sound->isEnabled());
    
    DEBUG_PRINTLN("TimerManager ready!");
}

void TimerManager::update() {
    // Update input
    input->update();
    
    // Handle current state
    switch (appState) {
        case AppState::MENU_PRESETS:
            handleMenuState();
            break;
        case AppState::TIMER_RUNNING:
            handleTimerRunningState();
            break;
        case AppState::TIMER_PAUSED:
            handleTimerPausedState();
            break;
        case AppState::CUSTOM_SETUP:
            handleCustomSetupState();
            break;
        case AppState::TIMER_FINISHED:
            handleFinishedState();
            break;
    }
    
    // Reset input states after processing
    input->resetButtonStates();
    
    // Small delay for loop timing
    delay(LOOP_DELAY_MS);
}

void TimerManager::handleMenuState() {
    // Joystick navigation
    if (input->wasJoystickMoved()) {
        JoystickDirection dir = input->getJoystickDirection();
        
        if (dir == JoystickDirection::UP) {
            if (selectedPreset > 0) {
                selectedPreset--;
                sound->playSelect();
                display->drawMenuScreen(selectedPreset, sound->isEnabled());
            }
        } else if (dir == JoystickDirection::DOWN) {
            if (selectedPreset < MAX_TIMERS - 1) {
                selectedPreset++;
                sound->playSelect();
                display->drawMenuScreen(selectedPreset, sound->isEnabled());
            }
        }
    }
    
    // Green button - select/start
    if (input->wasGreenButtonShortPress()) {
        if (selectedPreset == 8) {  // Custom timer
            appState = AppState::CUSTOM_SETUP;
            display->setNeedsFullRedraw();
            display->drawCustomSetupScreen(customHours, customMinutes, 
                                          customSeconds, customSelectedField);
            sound->playSelect();
        } else {
            startTimer(selectedPreset);
        }
    }
    
    // Red button long press - toggle sound
    if (input->wasRedButtonLongPress()) {
        sound->toggleEnabled();
        display->drawMenuScreen(selectedPreset, sound->isEnabled());
    }
}

void TimerManager::startTimer(uint8_t presetIndex) {
    const char* presetNames[] = {
        "1 minute", "3 minutes", "10 minutes", "15 minutes",
        "30 minutes", "45 minutes", "1 hour", "2 hours"
    };
    
    delete currentTimer;
    currentTimer = new Timer(presetIndex, presetNames[presetIndex], 
                            PRESET_DURATIONS[presetIndex]);
    currentTimer->start();
    
    appState = AppState::TIMER_RUNNING;
    display->setNeedsFullRedraw();
    sound->playStart();
}

void TimerManager::startCustomTimer() {
    uint32_t totalSeconds = customHours * 3600 + customMinutes * 60 + customSeconds;
    
    delete currentTimer;
    currentTimer = new Timer(8, "Custom", totalSeconds);
    currentTimer->start();
    
    appState = AppState::TIMER_RUNNING;
    display->setNeedsFullRedraw();
    sound->playStart();
}

void TimerManager::handleTimerRunningState() {
    // Update timer
    currentTimer->update();
    
    // Check if finished
    if (currentTimer->isFinished()) {
        appState = AppState::TIMER_FINISHED;
        sound->playFinish();
        display->blinkScreen();
        display->drawFinishedScreen(currentTimer);
        return;
    }
    
    // Play tick sound in last 10 seconds
    if (currentTimer->isWarning()) {
        uint32_t currentTime = millis();
        if (currentTime - lastTickSound >= 1000) {
            sound->playTick();
            lastTickSound = currentTime;
        }
    }
    
    // Update display (with throttling)
    uint32_t currentTime = millis();
    if (currentTime - lastScreenUpdate >= SCREEN_UPDATE_MS) {
        display->drawTimerScreen(currentTimer);
        lastScreenUpdate = currentTime;
    }
    
    // Joystick button - pause
    if (input->wasJoystickButtonShortPress()) {
        pauseTimer();
    }
    
    // Red button - reset
    if (input->wasRedButtonShortPress()) {
        resetTimer();
    }
}

void TimerManager::pauseTimer() {
    currentTimer->pause();
    appState = AppState::TIMER_PAUSED;
    sound->playPause();
}

void TimerManager::resumeTimer() {
    currentTimer->resume();
    appState = AppState::TIMER_RUNNING;
    sound->playResume();
}

void TimerManager::resetTimer() {
    currentTimer->reset();
    returnToMenu();
    sound->playReset();
}

void TimerManager::returnToMenu() {
    appState = AppState::MENU_PRESETS;
    display->setNeedsFullRedraw();
    display->drawMenuScreen(selectedPreset, sound->isEnabled());
}

void TimerManager::handleTimerPausedState() {
    // Update display
    uint32_t currentTime = millis();
    if (currentTime - lastScreenUpdate >= SCREEN_UPDATE_MS) {
        display->drawTimerScreen(currentTimer);
        lastScreenUpdate = currentTime;
    }
    
    // Joystick button - resume
    if (input->wasJoystickButtonShortPress()) {
        resumeTimer();
    }
    
    // Red button - reset
    if (input->wasRedButtonShortPress()) {
        resetTimer();
    }
}

void TimerManager::handleCustomSetupState() {
    // Joystick navigation
    if (input->wasJoystickMoved()) {
        JoystickDirection dir = input->getJoystickDirection();
        
        switch (dir) {
            case JoystickDirection::LEFT:
                prevField();
                break;
            case JoystickDirection::RIGHT:
                nextField();
                break;
            case JoystickDirection::UP:
                incrementField();
                break;
            case JoystickDirection::DOWN:
                decrementField();
                break;
            default:
                break;
        }
        
        display->drawCustomSetupScreen(customHours, customMinutes, 
                                      customSeconds, customSelectedField);
    }
    
    // Green button - start
    if (input->wasGreenButtonShortPress()) {
        startCustomTimer();
    }
    
    // Red button - cancel
    if (input->wasRedButtonShortPress()) {
        returnToMenu();
    }
}

void TimerManager::nextField() {
    customSelectedField++;
    if (customSelectedField > 2) customSelectedField = 0;
    sound->playSelect();
}

void TimerManager::prevField() {
    if (customSelectedField == 0) customSelectedField = 2;
    else customSelectedField--;
    sound->playSelect();
}

void TimerManager::incrementField() {
    switch (customSelectedField) {
        case 0: // Hours
            if (customHours < MAX_HOURS) customHours++;
            break;
        case 1: // Minutes
            if (customMinutes < MAX_MINUTES) customMinutes++;
            break;
        case 2: // Seconds
            if (customSeconds < MAX_SECONDS) customSeconds++;
            break;
    }
}

void TimerManager::decrementField() {
    switch (customSelectedField) {
        case 0: // Hours
            if (customHours > 0) customHours--;
            break;
        case 1: // Minutes
            if (customMinutes > 0) customMinutes--;
            break;
        case 2: // Seconds
            if (customSeconds > 0) customSeconds--;
            break;
    }
}

void TimerManager::handleFinishedState() {
    // Any button to reset
    if (input->wasJoystickButtonShortPress() || input->wasRedButtonShortPress()) {
        resetTimer();
    }
    
    // Continue blinking effect
    uint32_t currentTime = millis();
    if (currentTime - lastScreenUpdate >= 500) {
        isBlinking = !isBlinking;
        if (isBlinking) {
            display->blinkScreen();
        }
        lastScreenUpdate = currentTime;
    }
}
