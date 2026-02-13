#ifndef INPUT_H
#define INPUT_H

#include "Config.h"

enum class ButtonState {
    IDLE,
    PRESSED,
    SHORT_PRESS,
    LONG_PRESS,
    RELEASED
};

enum class JoystickDirection {
    NONE,
    UP,
    DOWN,
    LEFT,
    RIGHT
};

class Input {
private:
    // Button states
    bool greenBtnCurrent;
    bool greenBtnLast;
    uint32_t greenBtnPressTime;
    ButtonState greenBtnState;
    
    bool redBtnCurrent;
    bool redBtnLast;
    uint32_t redBtnPressTime;
    ButtonState redBtnState;
    
    // Joystick states
    uint16_t joyX;
    uint16_t joyY;
    bool joyBtnCurrent;
    bool joyBtnLast;
    uint32_t joyBtnPressTime;
    ButtonState joyBtnState;
    JoystickDirection joyDirection;
    uint32_t joyLastMoveTime;
    
    // Debounce
    uint32_t lastDebounceTime;
    
    // Helper methods
    bool readGreenButton();
    bool readRedButton();
    bool readJoystickButton();
    JoystickDirection readJoystickDirection();
    
public:
    Input();
    
    void begin();
    void update();
    
    // Green button (select/start)
    bool isGreenButtonPressed() { return greenBtnCurrent; }
    bool wasGreenButtonShortPress();
    bool wasGreenButtonLongPress();
    
    // Red button (cancel/back)
    bool isRedButtonPressed() { return redBtnCurrent; }
    bool wasRedButtonShortPress();
    bool wasRedButtonLongPress();
    
    // Joystick button (optional/alternative)
    bool isJoystickButtonPressed() { return joyBtnCurrent; }
    bool wasJoystickButtonShortPress();
    bool wasJoystickButtonLongPress();
    
    // Joystick direction
    JoystickDirection getJoystickDirection() { return joyDirection; }
    bool wasJoystickMoved() { return joyDirection != JoystickDirection::NONE; }
    
    // Reset states (call after processing)
    void resetButtonStates();
};

#endif // INPUT_H
