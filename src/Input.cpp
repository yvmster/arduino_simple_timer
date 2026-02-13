#include "Input.h"

Input::Input() 
    : greenBtnCurrent(false), greenBtnLast(false), greenBtnPressTime(0), 
      greenBtnState(ButtonState::IDLE),
      redBtnCurrent(false), redBtnLast(false), redBtnPressTime(0), 
      redBtnState(ButtonState::IDLE),
      joyX(512), joyY(512), joyBtnCurrent(false), joyBtnLast(false), 
      joyBtnPressTime(0), joyBtnState(ButtonState::IDLE),
      joyDirection(JoystickDirection::NONE), joyLastMoveTime(0),
      lastDebounceTime(0) {
}

void Input::begin() {
    // Configure pins
    pinMode(PIN_BTN_GREEN, INPUT_PULLUP);
    pinMode(PIN_BTN_RED, INPUT_PULLUP);
    pinMode(PIN_JOYSTICK_BTN, INPUT_PULLUP);
    
    // Initialize joystick center
    joyX = analogRead(PIN_JOYSTICK_X);
    joyY = analogRead(PIN_JOYSTICK_Y);
}

bool Input::readGreenButton() {
    return digitalRead(PIN_BTN_GREEN) == LOW;
}

bool Input::readRedButton() {
    return digitalRead(PIN_BTN_RED) == LOW;
}

bool Input::readJoystickButton() {
    return digitalRead(PIN_JOYSTICK_BTN) == LOW;
}

JoystickDirection Input::readJoystickDirection() {
    uint16_t x = analogRead(PIN_JOYSTICK_X);
    uint16_t y = analogRead(PIN_JOYSTICK_Y);
    
    // Check for significant movement from center
    int16_t deltaX = (int16_t)x - JOYSTICK_CENTER;
    int16_t deltaY = (int16_t)y - JOYSTICK_CENTER;
    
    // Must exceed threshold
    if (abs(deltaX) < JOYSTICK_THRESHOLD && abs(deltaY) < JOYSTICK_THRESHOLD) {
        return JoystickDirection::NONE;
    }
    
    // Determine dominant direction
    if (abs(deltaX) > abs(deltaY)) {
        return (deltaX > 0) ? JoystickDirection::RIGHT : JoystickDirection::LEFT;
    } else {
        return (deltaY > 0) ? JoystickDirection::DOWN : JoystickDirection::UP;
    }
}

void Input::update() {
    uint32_t currentTime = millis();
    
    // Debounce check
    if (currentTime - lastDebounceTime < DEBOUNCE_MS) {
        return;
    }
    lastDebounceTime = currentTime;
    
    // Read green button
    greenBtnLast = greenBtnCurrent;
    greenBtnCurrent = readGreenButton();
    
    if (greenBtnCurrent && !greenBtnLast) {
        // Button just pressed
        greenBtnPressTime = currentTime;
        greenBtnState = ButtonState::PRESSED;
    } else if (!greenBtnCurrent && greenBtnLast) {
        // Button released
        if (greenBtnState == ButtonState::PRESSED) {
            uint32_t pressDuration = currentTime - greenBtnPressTime;
            if (pressDuration >= LONG_PRESS_MS) {
                greenBtnState = ButtonState::LONG_PRESS;
            } else {
                greenBtnState = ButtonState::SHORT_PRESS;
            }
        }
    }
    
    // Read red button
    redBtnLast = redBtnCurrent;
    redBtnCurrent = readRedButton();
    
    if (redBtnCurrent && !redBtnLast) {
        // Button just pressed
        redBtnPressTime = currentTime;
        redBtnState = ButtonState::PRESSED;
    } else if (!redBtnCurrent && redBtnLast) {
        // Button released
        if (redBtnState == ButtonState::PRESSED) {
            uint32_t pressDuration = currentTime - redBtnPressTime;
            if (pressDuration >= LONG_PRESS_MS) {
                redBtnState = ButtonState::LONG_PRESS;
            } else {
                redBtnState = ButtonState::SHORT_PRESS;
            }
        }
    }
    
    // Read joystick button
    joyBtnLast = joyBtnCurrent;
    joyBtnCurrent = readJoystickButton();
    
    if (joyBtnCurrent && !joyBtnLast) {
        joyBtnPressTime = currentTime;
        joyBtnState = ButtonState::PRESSED;
    } else if (!joyBtnCurrent && joyBtnLast) {
        if (joyBtnState == ButtonState::PRESSED) {
            uint32_t pressDuration = currentTime - joyBtnPressTime;
            if (pressDuration >= LONG_PRESS_MS) {
                joyBtnState = ButtonState::LONG_PRESS;
            } else {
                joyBtnState = ButtonState::SHORT_PRESS;
            }
        }
    }
    
    // Read joystick direction with repeat delay
    JoystickDirection newDir = readJoystickDirection();
    if (newDir != joyDirection) {
        // Direction changed
        joyDirection = newDir;
        joyLastMoveTime = currentTime;
    } else if (newDir != JoystickDirection::NONE) {
        // Same direction held - check for repeat
        if (currentTime - joyLastMoveTime > 300) { // 300ms repeat delay
            joyLastMoveTime = currentTime;
            // Keep direction active for processing
        } else {
            joyDirection = JoystickDirection::NONE; // Suppress repeat
        }
    }
}

bool Input::wasGreenButtonShortPress() {
    return greenBtnState == ButtonState::SHORT_PRESS;
}

bool Input::wasGreenButtonLongPress() {
    return greenBtnState == ButtonState::LONG_PRESS;
}

bool Input::wasRedButtonShortPress() {
    return redBtnState == ButtonState::SHORT_PRESS;
}

bool Input::wasRedButtonLongPress() {
    return redBtnState == ButtonState::LONG_PRESS;
}

bool Input::wasJoystickButtonShortPress() {
    return joyBtnState == ButtonState::SHORT_PRESS;
}

bool Input::wasJoystickButtonLongPress() {
    return joyBtnState == ButtonState::LONG_PRESS;
}

void Input::resetButtonStates() {
    if (greenBtnState == ButtonState::SHORT_PRESS || 
        greenBtnState == ButtonState::LONG_PRESS) {
        greenBtnState = ButtonState::IDLE;
    }
    
    if (redBtnState == ButtonState::SHORT_PRESS || 
        redBtnState == ButtonState::LONG_PRESS) {
        redBtnState = ButtonState::IDLE;
    }
    
    if (joyBtnState == ButtonState::SHORT_PRESS || 
        joyBtnState == ButtonState::LONG_PRESS) {
        joyBtnState = ButtonState::IDLE;
    }
}
