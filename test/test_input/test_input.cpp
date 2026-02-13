// Test for Input class with inline implementation
#include <unity.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// Mock Arduino
#define HIGH 1
#define LOW 0
#define INPUT_PULLUP 2

static unsigned long mockMillis = 0;
static int mockGreenBtn = HIGH;
static int mockRedBtn = HIGH;
static int mockJoyBtn = HIGH;
static int mockJoyX = 512;
static int mockJoyY = 512;

extern "C" {
    unsigned long millis() { return mockMillis; }
    void delay(unsigned long ms) { mockMillis += ms; }
    int digitalRead(uint8_t pin) {
        if (pin == 14) return mockGreenBtn;  // A0
        if (pin == 17) return mockRedBtn;    // A3
        if (pin == 2) return mockJoyBtn;     // D2
        return HIGH;
    }
    void digitalWrite(uint8_t, uint8_t) {}
    void pinMode(uint8_t, uint8_t) {}
    int analogRead(uint8_t pin) {
        if (pin == 15) return mockJoyX;      // A1
        if (pin == 16) return mockJoyY;      // A2
        return 512;
    }
}

// Input implementation
#define PIN_BTN_GREEN 14
#define PIN_BTN_RED 17
#define PIN_JOYSTICK_X 15
#define PIN_JOYSTICK_Y 16
#define PIN_JOYSTICK_BTN 2
#define LONG_PRESS_MS 500
#define DEBOUNCE_MS 20
#define JOYSTICK_THRESHOLD 200
#define JOYSTICK_CENTER 512

enum class ButtonState { IDLE, PRESSED, SHORT_PRESS, LONG_PRESS };
enum class JoystickDirection { NONE, UP, DOWN, LEFT, RIGHT };

class Input {
private:
    bool greenBtnCurrent, greenBtnLast;
    bool redBtnCurrent, redBtnLast;
    bool joyBtnCurrent, joyBtnLast;
    uint32_t greenBtnPressTime, redBtnPressTime, joyBtnPressTime;
    ButtonState greenBtnState, redBtnState, joyBtnState;
    JoystickDirection joyDirection;
    uint32_t lastDebounceTime;

public:
    Input() : greenBtnCurrent(false), greenBtnLast(false), redBtnCurrent(false), redBtnLast(false),
              joyBtnCurrent(false), joyBtnLast(false), greenBtnPressTime(0), redBtnPressTime(0),
              joyBtnPressTime(0), greenBtnState(ButtonState::IDLE), redBtnState(ButtonState::IDLE),
              joyBtnState(ButtonState::IDLE), joyDirection(JoystickDirection::NONE), lastDebounceTime(0) {}

    void begin() {}

    void update() {
        uint32_t currentTime = millis();
        if (currentTime - lastDebounceTime < DEBOUNCE_MS) return;
        lastDebounceTime = currentTime;

        // Green button
        greenBtnLast = greenBtnCurrent;
        greenBtnCurrent = (digitalRead(PIN_BTN_GREEN) == LOW);
        if (greenBtnCurrent && !greenBtnLast) {
            greenBtnPressTime = currentTime;
            greenBtnState = ButtonState::PRESSED;
        } else if (!greenBtnCurrent && greenBtnLast && greenBtnState == ButtonState::PRESSED) {
            greenBtnState = (currentTime - greenBtnPressTime >= LONG_PRESS_MS) ?
                           ButtonState::LONG_PRESS : ButtonState::SHORT_PRESS;
        }

        // Red button
        redBtnLast = redBtnCurrent;
        redBtnCurrent = (digitalRead(PIN_BTN_RED) == LOW);
        if (redBtnCurrent && !redBtnLast) {
            redBtnPressTime = currentTime;
            redBtnState = ButtonState::PRESSED;
        } else if (!redBtnCurrent && redBtnLast && redBtnState == ButtonState::PRESSED) {
            redBtnState = (currentTime - redBtnPressTime >= LONG_PRESS_MS) ?
                         ButtonState::LONG_PRESS : ButtonState::SHORT_PRESS;
        }

        // Joystick
        int x = analogRead(PIN_JOYSTICK_X) - JOYSTICK_CENTER;
        int y = analogRead(PIN_JOYSTICK_Y) - JOYSTICK_CENTER;
        if (abs(x) < JOYSTICK_THRESHOLD && abs(y) < JOYSTICK_THRESHOLD) {
            joyDirection = JoystickDirection::NONE;
        } else if (abs(x) > abs(y)) {
            joyDirection = (x > 0) ? JoystickDirection::RIGHT : JoystickDirection::LEFT;
        } else {
            joyDirection = (y > 0) ? JoystickDirection::DOWN : JoystickDirection::UP;
        }
    }

    bool isGreenButtonPressed() { return greenBtnCurrent; }
    bool isRedButtonPressed() { return redBtnCurrent; }
    bool wasGreenButtonShortPress() { return greenBtnState == ButtonState::SHORT_PRESS; }
    bool wasGreenButtonLongPress() { return greenBtnState == ButtonState::LONG_PRESS; }
    bool wasRedButtonShortPress() { return redBtnState == ButtonState::SHORT_PRESS; }
    bool wasRedButtonLongPress() { return redBtnState == ButtonState::LONG_PRESS; }
    JoystickDirection getJoystickDirection() { return joyDirection; }
    bool wasJoystickMoved() { return joyDirection != JoystickDirection::NONE; }

    void resetButtonStates() {
        if (greenBtnState == ButtonState::SHORT_PRESS || greenBtnState == ButtonState::LONG_PRESS)
            greenBtnState = ButtonState::IDLE;
        if (redBtnState == ButtonState::SHORT_PRESS || redBtnState == ButtonState::LONG_PRESS)
            redBtnState = ButtonState::IDLE;
    }
};

void setUp(void) {
    mockMillis = 0;
    mockGreenBtn = HIGH;
    mockRedBtn = HIGH;
    mockJoyBtn = HIGH;
    mockJoyX = 512;
    mockJoyY = 512;
}

void tearDown(void) {}

void test_input_constructor(void) {
    Input input;
    TEST_ASSERT_FALSE(input.isGreenButtonPressed());
}

void test_input_green_button(void) {
    Input input;
    input.begin();
    mockGreenBtn = LOW;
    mockMillis = 100;
    input.update();
    TEST_ASSERT_TRUE(input.isGreenButtonPressed());
}

void test_input_green_short_press(void) {
    Input input;
    input.begin();
    mockGreenBtn = LOW;
    mockMillis = 100;
    input.update();
    mockGreenBtn = HIGH;
    mockMillis = 200;
    input.update();
    TEST_ASSERT_TRUE(input.wasGreenButtonShortPress());
}

void test_input_green_long_press(void) {
    Input input;
    input.begin();
    mockGreenBtn = LOW;
    mockMillis = 100;
    input.update();
    mockGreenBtn = HIGH;
    mockMillis = 700;
    input.update();
    TEST_ASSERT_TRUE(input.wasGreenButtonLongPress());
}

void test_input_joystick_up(void) {
    Input input;
    input.begin();
    mockJoyY = 200;
    mockMillis = 100;
    input.update();
    TEST_ASSERT_EQUAL((int)JoystickDirection::UP, (int)input.getJoystickDirection());
}

void test_input_joystick_down(void) {
    Input input;
    input.begin();
    mockJoyY = 800;
    mockMillis = 100;
    input.update();
    TEST_ASSERT_EQUAL((int)JoystickDirection::DOWN, (int)input.getJoystickDirection());
}

void test_input_joystick_left(void) {
    Input input;
    input.begin();
    mockJoyX = 200;
    mockMillis = 100;
    input.update();
    TEST_ASSERT_EQUAL((int)JoystickDirection::LEFT, (int)input.getJoystickDirection());
}

void test_input_joystick_right(void) {
    Input input;
    input.begin();
    mockJoyX = 800;
    mockMillis = 100;
    input.update();
    TEST_ASSERT_EQUAL((int)JoystickDirection::RIGHT, (int)input.getJoystickDirection());
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_input_constructor);
    RUN_TEST(test_input_green_button);
    RUN_TEST(test_input_green_short_press);
    RUN_TEST(test_input_green_long_press);
    RUN_TEST(test_input_joystick_up);
    RUN_TEST(test_input_joystick_down);
    RUN_TEST(test_input_joystick_left);
    RUN_TEST(test_input_joystick_right);
    return UNITY_END();
}
