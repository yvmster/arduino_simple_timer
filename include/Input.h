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
    bool readRedButton();
    bool readJoystickButton();
    JoystickDirection readJoystickDirection();
    
public:
    Input();
    
    void begin();
    void update();
    
    // Red button
    bool isRedButtonPressed() { return redBtnCurrent; }
    bool wasRedButtonShortPress();
    bool wasRedButtonLongPress();
    
    // Joystick button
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
