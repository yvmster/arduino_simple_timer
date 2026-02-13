#include "Config.h"
#include "TimerManager.h"

TimerManager* timerManager = nullptr;

void setup() {
    // Initialize timer manager
    timerManager = new TimerManager();
    timerManager->begin();
}

void loop() {
    // Main update loop
    if (timerManager) {
        timerManager->update();
    }
}