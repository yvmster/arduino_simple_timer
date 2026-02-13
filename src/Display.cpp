#include "Display.h"
#include "Timer.h"
#include <SPI.h>

// Preset names
const char* PRESET_NAMES[] = {
    "1 минута",
    "3 минуты", 
    "10 минут",
    "15 минут",
    "30 минут",
    "45 минут",
    "1 час",
    "2 часа",
    "Кастомный"
};

Display::Display() : tft(nullptr), lastProgressPercent(255), needsFullRedraw(true) {
    lastTimeString[0] = '\0';
}

Display::~Display() {
    delete tft;
}

void Display::begin() {
    // Configure pins manually first
    pinMode(PIN_TFT_CS, OUTPUT);
    pinMode(PIN_TFT_DC, OUTPUT);
    pinMode(PIN_TFT_RST, OUTPUT);
    
    // Hardware reset sequence for ILI9486
    digitalWrite(PIN_TFT_RST, HIGH);
    delay(10);
    digitalWrite(PIN_TFT_RST, LOW);
    delay(20);  // Hold reset low for 20ms
    digitalWrite(PIN_TFT_RST, HIGH);
    delay(150); // Wait for display to initialize
    
    // Initialize SPI first
    SPI.begin();
    SPI.setClockDivider(SPI_CLOCK_DIV2);  // 8MHz on 16MHz Arduino
    SPI.setDataMode(SPI_MODE0);
    SPI.setBitOrder(MSBFIRST);
    
    // Create and initialize display
    tft = new Adafruit_ILI9341(PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);
    tft->begin();
    
    // Additional delay after begin
    delay(100);
    
    tft->setRotation(SCREEN_ROTATION);
    tft->fillScreen(COLOR_BACKGROUND);
    
    // Clear the "needs redraw" flag since we just initialized
    needsFullRedraw = false;
}

void Display::clear() {
    tft->fillScreen(COLOR_BACKGROUND);
    needsFullRedraw = true;
}

void Display::drawCircleProgress(uint8_t percent, bool isWarning) {
    uint16_t color = isWarning ? COLOR_PROGRESS_WARN : COLOR_PROGRESS_RUN;
    
    // Draw background circle (gray)
    for (uint8_t i = 0; i < CIRCLE_LINE_WIDTH; i++) {
        tft->drawCircle(CIRCLE_CENTER_X, CIRCLE_CENTER_Y, 
                       (CIRCLE_DIAMETER / 2) - i, COLOR_PROGRESS_BG);
    }
    
    // Draw progress arc
    // Convert percent to angle (0-360 degrees, starting from top)
    float endAngle = (percent / 100.0f) * 360.0f - 90.0f; // -90 to start from top
    float startAngle = -90.0f;
    
    drawCircleArc(CIRCLE_CENTER_X, CIRCLE_CENTER_Y, CIRCLE_DIAMETER / 2 - CIRCLE_LINE_WIDTH / 2,
                  startAngle, endAngle, color, CIRCLE_LINE_WIDTH);
}

void Display::drawCircleArc(int16_t x, int16_t y, int16_t radius, 
                            float startAngle, float endAngle, 
                            uint16_t color, uint8_t thickness) {
    // Optimized implementation - fewer steps for better performance
    int16_t steps = 60; // Reduced from 120 for better performance
    float angleStep = (endAngle - startAngle) / steps;
    
    int16_t lastX = x + radius * cos(startAngle * PI / 180.0f);
    int16_t lastY = y + radius * sin(startAngle * PI / 180.0f);
    
    for (int16_t i = 1; i <= steps; i++) {
        float angle = startAngle + i * angleStep;
        int16_t newX = x + radius * cos(angle * PI / 180.0f);
        int16_t newY = y + radius * sin(angle * PI / 180.0f);
        
        // Draw thick line using single drawLine with thickness
        for (int8_t t = -thickness / 2; t <= thickness / 2; t++) {
            tft->drawLine(lastX + t, lastY + t, newX + t, newY + t, color);
        }
        
        lastX = newX;
        lastY = newY;
    }
}

void Display::drawTitle(const char* title) {
    tft->setTextSize(FONT_TITLE_SIZE);
    tft->setTextColor(COLOR_TITLE);
    
    int16_t x1, y1;
    uint16_t w, h;
    tft->getTextBounds(title, 0, 0, &x1, &y1, &w, &h);
    
    tft->setCursor((SCREEN_WIDTH - w) / 2, TITLE_Y);
    tft->println(title);
}

void Display::drawTimeInCenter(const char* timeStr, uint16_t color) {
    tft->setTextSize(FONT_TIME_SIZE);
    tft->setTextColor(color);
    
    int16_t x1, y1;
    uint16_t w, h;
    tft->getTextBounds(timeStr, 0, 0, &x1, &y1, &w, &h);
    
    // Position in center of circle
    int16_t textX = CIRCLE_CENTER_X - w / 2;
    int16_t textY = CIRCLE_CENTER_Y - h / 2;
    
    tft->setCursor(textX, textY);
    tft->println(timeStr);
}

void Display::drawMenuScreen(uint8_t selectedIndex, bool soundEnabled) {
    if (needsFullRedraw) {
        clear();
        
        // Title
        tft->setTextSize(FONT_TITLE_SIZE);
        tft->setTextColor(COLOR_TITLE);
        tft->setCursor(70, TITLE_Y);
        tft->println("SIMPLE TIMER");
        
        // Divider line
        tft->drawLine(20, 60, SCREEN_WIDTH - 20, 60, COLOR_GRAY);
        
        needsFullRedraw = false;
    }
    
    // Draw menu items
    for (uint8_t i = 0; i < MAX_TIMERS; i++) {
        int16_t y = MENU_START_Y + i * MENU_ITEM_HEIGHT;
        
        // Clear line area
        tft->fillRect(10, y, SCREEN_WIDTH - 20, MENU_ITEM_HEIGHT - 5, COLOR_BACKGROUND);
        
        // Draw selection indicator
        if (i == selectedIndex) {
            tft->fillRect(10, y, SCREEN_WIDTH - 20, MENU_ITEM_HEIGHT - 5, COLOR_DARK_GRAY);
            tft->setTextColor(COLOR_MENU_SELECTED);
            tft->setCursor(20, y + 8);
            tft->print("> ");
        } else {
            tft->setTextColor(COLOR_MENU_ITEM);
            tft->setCursor(35, y + 8);
        }
        
        // Draw preset name
        tft->setTextSize(FONT_MENU_SIZE);
        tft->println(PRESET_NAMES[i]);
    }
    
    // Sound indicator at bottom
    tft->fillRect(10, INFO_Y, SCREEN_WIDTH - 20, 25, COLOR_BACKGROUND);
    tft->setTextSize(FONT_SMALL_SIZE);
    tft->setTextColor(COLOR_TEXT);
    tft->setCursor(20, INFO_Y + 5);
    tft->print("Звук: ");
    tft->print(soundEnabled ? "[ON]  " : "[OFF] ");
    tft->print(soundEnabled ? "\x07" : "X"); // Bell or X character
}

void Display::drawTimerScreen(Timer* timer) {
    char timeStr[10];
    timer->getTimeString(timeStr, sizeof(timeStr));
    
    uint8_t progress = timer->getProgressPercent();
    bool isWarning = timer->isWarning();
    
    // Check if time changed
    if (needsFullRedraw || strcmp(timeStr, lastTimeString) != 0 || 
        progress != lastProgressPercent) {
        
        if (needsFullRedraw) {
            clear();
            needsFullRedraw = false;
        }
        
        // Clear circle area for redraw
        tft->fillRect(CIRCLE_CENTER_X - CIRCLE_DIAMETER/2 - 5, 
                      CIRCLE_CENTER_Y - CIRCLE_DIAMETER/2 - 5,
                      CIRCLE_DIAMETER + 10, CIRCLE_DIAMETER + 10, 
                      COLOR_BACKGROUND);
        
        // Draw progress circle
        drawCircleProgress(progress, isWarning);
        
        // Draw time in center
        drawTimeInCenter(timeStr, isWarning ? COLOR_PROGRESS_WARN : COLOR_TEXT);
        
        // Update last values
        strcpy(lastTimeString, timeStr);
        lastProgressPercent = progress;
    }
    
    // Always update title (in case it changed)
    tft->fillRect(0, TITLE_Y - 5, SCREEN_WIDTH, 25, COLOR_BACKGROUND);
    drawTitle(timer->getName());
}

void Display::drawCustomSetupScreen(uint8_t hours, uint8_t minutes, uint8_t seconds, 
                                    uint8_t selectedField) {
    if (needsFullRedraw) {
        clear();
        drawTitle("УСТАНОВИТЬ ВРЕМЯ");
        needsFullRedraw = false;
    }
    
    // Clear time display area
    tft->fillRect(50, 150, SCREEN_WIDTH - 100, 80, COLOR_BACKGROUND);
    
    // Draw time fields
    tft->setTextSize(FONT_TIME_SIZE);
    
    // Hours
    tft->setTextColor(selectedField == 0 ? COLOR_HIGHLIGHT : COLOR_TEXT);
    tft->setCursor(60, 160);
    if (hours < 10) tft->print("0");
    tft->print(hours);
    
    // Colon
    tft->setTextColor(COLOR_TEXT);
    tft->setCursor(115, 160);
    tft->print(":");
    
    // Minutes
    tft->setTextColor(selectedField == 1 ? COLOR_HIGHLIGHT : COLOR_TEXT);
    tft->setCursor(135, 160);
    if (minutes < 10) tft->print("0");
    tft->print(minutes);
    
    // Colon
    tft->setTextColor(COLOR_TEXT);
    tft->setCursor(190, 160);
    tft->print(":");
    
    // Seconds
    tft->setTextColor(selectedField == 2 ? COLOR_HIGHLIGHT : COLOR_TEXT);
    tft->setCursor(210, 160);
    if (seconds < 10) tft->print("0");
    tft->print(seconds);
    
    // Labels
    tft->setTextSize(FONT_SMALL_SIZE);
    tft->setTextColor(COLOR_GRAY);
    tft->setCursor(70, 210);
    tft->print("ЧЧ");
    tft->setCursor(145, 210);
    tft->print("MM");
    tft->setCursor(220, 210);
    tft->print("СС");
    
    // Help text
    tft->setTextColor(COLOR_TEXT);
    tft->setCursor(20, 300);
    tft->print("<- -> Выбор поля");
    tft->setCursor(20, 320);
    tft->print("^ v Изменить");
    
    // Start button hint
    tft->setTextColor(COLOR_GREEN);
    tft->setCursor(80, 380);
    tft->print("[ЗАПУСТИТЬ]");
}

void Display::drawFinishedScreen(Timer* timer) {
    clear();
    
    // Title
    drawTitle(timer->getName());
    
    // Draw completed circle (full red)
    for (uint8_t i = 0; i < CIRCLE_LINE_WIDTH; i++) {
        tft->drawCircle(CIRCLE_CENTER_X, CIRCLE_CENTER_Y, 
                       (CIRCLE_DIAMETER / 2) - i, COLOR_PROGRESS_WARN);
    }
    
    // Time 00:00:00
    tft->setTextSize(FONT_TIME_SIZE);
    tft->setTextColor(COLOR_PROGRESS_WARN);
    tft->setCursor(90, CIRCLE_CENTER_Y - 15);
    tft->print("00:00");
    
    // Finished text
    tft->setTextSize(FONT_TITLE_SIZE);
    tft->setTextColor(COLOR_RED);
    tft->setCursor(80, CIRCLE_CENTER_Y + 60);
    tft->print("ГОТОВО!");
    
    // Instructions
    tft->setTextSize(FONT_MENU_SIZE);
    tft->setTextColor(COLOR_TEXT);
    tft->setCursor(40, 400);
    tft->print("Кнопка - сброс");
}

void Display::blinkScreen() {
    for (uint8_t i = 0; i < 3; i++) {
        // Invert colors
        tft->invertDisplay(true);
        delay(200);
        tft->invertDisplay(false);
        delay(200);
    }
}
