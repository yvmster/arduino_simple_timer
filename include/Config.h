#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <stdint.h>
#include <stddef.h>

// ============================================
// DEBUG
// ============================================
#ifndef DEBUG_ENABLED
#define DEBUG_ENABLED false
#endif

#if DEBUG_ENABLED
  #define DEBUG_BEGIN(baud) Serial.begin(baud)
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
  #define DEBUG_PRINTF(fmt, ...) Serial.printf(fmt, __VA_ARGS__)
#else
  #define DEBUG_BEGIN(baud)
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
  #define DEBUG_PRINTF(fmt, ...)
#endif

// ============================================
// PINS
// ============================================

// Display (SPI)
#define PIN_TFT_CS      10
#define PIN_TFT_DC      9
#define PIN_TFT_RST     8

// Joystick
#define PIN_JOYSTICK_X  A1
#define PIN_JOYSTICK_Y  A2
#define PIN_JOYSTICK_BTN 2

// Buttons
#define PIN_BTN_GREEN   A0
#define PIN_BTN_RED     A3

// Buzzer
#define PIN_BUZZER      3

// ============================================
// DISPLAY SETTINGS
// ============================================
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   480
#define SCREEN_ROTATION 0   // Portrait

// ============================================
// COLORS (RGB565)
// ============================================
#define COLOR_BLACK     0x0000
#define COLOR_WHITE     0xFFFF
#define COLOR_RED       0xF800
#define COLOR_GREEN     0x07E0
#define COLOR_BLUE      0x001F
#define COLOR_YELLOW    0xFFE0
#define COLOR_CYAN      0x07FF
#define COLOR_MAGENTA   0xF81F
#define COLOR_GRAY      0x4208
#define COLOR_DARK_GRAY 0x2104
#define COLOR_ORANGE    0xFD20

// UI Colors
#define COLOR_BACKGROUND    COLOR_BLACK
#define COLOR_TEXT          COLOR_WHITE
#define COLOR_PROGRESS_BG   COLOR_GRAY
#define COLOR_PROGRESS_RUN  COLOR_GREEN
#define COLOR_PROGRESS_WARN COLOR_RED
#define COLOR_HIGHLIGHT     COLOR_YELLOW
#define COLOR_TITLE         COLOR_CYAN
#define COLOR_MENU_ITEM     COLOR_WHITE
#define COLOR_MENU_SELECTED COLOR_YELLOW

// ============================================
// TIMING
// ============================================
#define LOOP_DELAY_MS       50      // Main loop delay
#define LONG_PRESS_MS       500     // Long press threshold
#define DEBOUNCE_MS         20      // Button debounce
#define JOYSTICK_THRESHOLD  200     // Joystick movement threshold
#define JOYSTICK_CENTER     512     // Joystick center value
#define SCREEN_UPDATE_MS    100     // Screen refresh rate

// ============================================
// UI SIZES
// ============================================
// Circle progress indicator
#define CIRCLE_DIAMETER     200
#define CIRCLE_LINE_WIDTH   20
#define CIRCLE_CENTER_X     (SCREEN_WIDTH / 2)
#define CIRCLE_CENTER_Y     (SCREEN_HEIGHT - 150)

// Fonts
#define FONT_TITLE_SIZE     2       // 18px approx
#define FONT_TIME_SIZE      4       // 48px approx
#define FONT_MENU_SIZE      2       // 16px approx
#define FONT_SMALL_SIZE     1       // 12px approx

// Layout
#define TITLE_Y             30
#define MENU_START_Y        80
#define MENU_ITEM_HEIGHT    35
#define INFO_Y              (SCREEN_HEIGHT - 30)

// ============================================
// TIMER SETTINGS
// ============================================
#define MAX_TIMERS          9
#define MAX_HOURS           9
#define MAX_MINUTES         59
#define MAX_SECONDS         59
#define WARNING_TIME_SEC    10      // Turn red in last 10 seconds

// Presets (in seconds)
#define PRESET_1M           60
#define PRESET_3M           180
#define PRESET_10M          600
#define PRESET_15M          900
#define PRESET_30M          1800
#define PRESET_45M          2700
#define PRESET_1H           3600
#define PRESET_2H           7200

// ============================================
// EEPROM ADDRESSES
// ============================================
#define EEPROM_SOUND_ENABLED    0   // 1 byte
#define EEPROM_CHECKSUM         1   // 1 byte (simple validation)
#define EEPROM_MAGIC_VALUE      0x42

// ============================================
// SOUND SETTINGS
// ============================================
#define SOUND_ENABLED_DEFAULT   true

// Frequencies
#define FREQ_LOW        300
#define FREQ_MEDIUM     600
#define FREQ_HIGH       1000
#define FREQ_VERY_HIGH  1200

// Durations
#define DURATION_SHORT  50
#define DURATION_MEDIUM 100
#define DURATION_LONG   200

// ============================================
// STATES
// ============================================
enum class AppState {
    MENU_PRESETS,       // Select from 9 presets
    TIMER_RUNNING,      // Active timer with progress
    TIMER_PAUSED,       // Paused timer
    CUSTOM_SETUP,       // Setting custom time
    TIMER_FINISHED      // Timer completed
};

enum class TimerState {
    IDLE,
    RUNNING,
    PAUSED,
    FINISHED
};

#endif // CONFIG_H
