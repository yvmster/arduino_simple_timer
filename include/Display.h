#ifndef DISPLAY_H
#define DISPLAY_H

#include "Config.h"
#include <Adafruit_GFX.h>
#include <Waveshare_ILI9486.h>

class Timer;  // Forward declaration

class Display {
private:
    Waveshare_ILI9486* tft;
    
    // Screen state for partial updates
    char lastTimeString[10];
    uint8_t lastProgressPercent;
    bool needsFullRedraw;
    bool circleBgDrawn;
    
    // Drawing helpers
    void drawCircleProgress(uint8_t percent, bool isWarning);
    void drawCircleArc(int16_t x, int16_t y, int16_t radius, 
                       float startAngle, float endAngle, 
                       uint16_t color, uint8_t thickness);
    void fillCircleHelper(int16_t x0, int16_t y0, int16_t r, 
                          uint8_t cornername, int16_t delta, uint16_t color);
    
public:
    Display();
    ~Display();
    
    void begin();
    void clear();
    
    // Screen drawing
    void drawMenuScreen(uint8_t selectedIndex, bool soundEnabled);
    void drawTimerScreen(Timer* timer);
    void drawCustomSetupScreen(uint8_t hours, uint8_t minutes, uint8_t seconds, 
                               uint8_t selectedField);
    void drawFinishedScreen(Timer* timer);
    
    // Blinking effect for finish
    void blinkScreen();
    
    // Helper methods
    void setNeedsFullRedraw() { needsFullRedraw = true; }
    
private:
    void drawPresetName(uint8_t index);
    void drawTimeInCenter(const char* timeStr, uint16_t color);
    void drawTitle(const char* title);
};

#endif // DISPLAY_H
