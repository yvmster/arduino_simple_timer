#include <unity.h>
#include "Input.h"

// Mock functions for Arduino hardware calls
static int mockGreenButtonState = HIGH;
static int mockRedButtonState = HIGH;
static int mockJoyButtonState = HIGH;
static int mockJoyX = 512;
static int mockJoyY = 512;
static unsigned long mockMillis = 0;

// Override Arduino functions for testing
int digitalRead(uint8_t pin) {
    switch(pin) {
        case PIN_BTN_GREEN: return mockGreenButtonState;
        case PIN_BTN_RED: return mockRedButtonState;
        case PIN_JOYSTICK_BTN: return mockJoyButtonState;
        default: return HIGH;
    }
}

int analogRead(uint8_t pin) {
    switch(pin) {
        case PIN_JOYSTICK_X: return mockJoyX;
        case PIN_JOYSTICK_Y: return mockJoyY;
        default: return 512;
    }
}

unsigned long millis(void) {
    return mockMillis;
}

void pinMode(uint8_t pin, uint8_t mode) {
    // Mock - do nothing
}

void setUp(void) {
    // Reset mocks before each test
    mockGreenButtonState = HIGH;
    mockRedButtonState = HIGH;
    mockJoyButtonState = HIGH;
    mockJoyX = 512;
    mockJoyY = 512;
    mockMillis = 0;
}

void tearDown(void) {
    // Clean up after each test
}

// Test Input constructor
void test_input_constructor(void) {
    Input input;
    // Should initialize without errors
    TEST_ASSERT_FALSE(input.isGreenButtonPressed());
    TEST_ASSERT_FALSE(input.isRedButtonPressed());
    TEST_ASSERT_FALSE(input.isJoystickButtonPressed());
}

// Test button initialization
void test_input_begin(void) {
    Input input;
    input.begin();
    // begin() should not crash
    TEST_ASSERT_TRUE(true);
}

// Test green button press detection
void test_input_green_button_press(void) {
    Input input;
    input.begin();
    
    // Simulate button press
    mockGreenButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_TRUE(input.isGreenButtonPressed());
}

// Test green button short press
void test_input_green_button_short_press(void) {
    Input input;
    input.begin();
    
    // Press button
    mockGreenButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    // Release button (short press < 500ms)
    mockGreenButtonState = HIGH;
    mockMillis = 200;
    input.update();
    
    TEST_ASSERT_TRUE(input.wasGreenButtonShortPress());
    TEST_ASSERT_FALSE(input.wasGreenButtonLongPress());
}

// Test green button long press
void test_input_green_button_long_press(void) {
    Input input;
    input.begin();
    
    // Press button
    mockGreenButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    // Release button after long press (> 500ms)
    mockGreenButtonState = HIGH;
    mockMillis = 700;
    input.update();
    
    TEST_ASSERT_FALSE(input.wasGreenButtonShortPress());
    TEST_ASSERT_TRUE(input.wasGreenButtonLongPress());
}

// Test red button press detection
void test_input_red_button_press(void) {
    Input input;
    input.begin();
    
    // Simulate button press
    mockRedButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_TRUE(input.isRedButtonPressed());
}

// Test red button short press
void test_input_red_button_short_press(void) {
    Input input;
    input.begin();
    
    // Press button
    mockRedButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    // Release button (short press < 500ms)
    mockRedButtonState = HIGH;
    mockMillis = 200;
    input.update();
    
    TEST_ASSERT_TRUE(input.wasRedButtonShortPress());
    TEST_ASSERT_FALSE(input.wasRedButtonLongPress());
}

// Test red button long press
void test_input_red_button_long_press(void) {
    Input input;
    input.begin();
    
    // Press button
    mockRedButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    // Release button after long press
    mockRedButtonState = HIGH;
    mockMillis = 700;
    input.update();
    
    TEST_ASSERT_FALSE(input.wasRedButtonShortPress());
    TEST_ASSERT_TRUE(input.wasRedButtonLongPress());
}

// Test joystick button press
void test_input_joystick_button_press(void) {
    Input input;
    input.begin();
    
    // Simulate button press
    mockJoyButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_TRUE(input.isJoystickButtonPressed());
}

// Test joystick UP direction
void test_input_joystick_up(void) {
    Input input;
    input.begin();
    
    // Simulate joystick UP (Y < center - threshold)
    mockJoyY = 200;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_EQUAL(JoystickDirection::UP, input.getJoystickDirection());
    TEST_ASSERT_TRUE(input.wasJoystickMoved());
}

// Test joystick DOWN direction
void test_input_joystick_down(void) {
    Input input;
    input.begin();
    
    // Simulate joystick DOWN (Y > center + threshold)
    mockJoyY = 800;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_EQUAL(JoystickDirection::DOWN, input.getJoystickDirection());
    TEST_ASSERT_TRUE(input.wasJoystickMoved());
}

// Test joystick LEFT direction
void test_input_joystick_left(void) {
    Input input;
    input.begin();
    
    // Simulate joystick LEFT (X < center - threshold)
    mockJoyX = 200;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_EQUAL(JoystickDirection::LEFT, input.getJoystickDirection());
    TEST_ASSERT_TRUE(input.wasJoystickMoved());
}

// Test joystick RIGHT direction
void test_input_joystick_right(void) {
    Input input;
    input.begin();
    
    // Simulate joystick RIGHT (X > center + threshold)
    mockJoyX = 800;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_EQUAL(JoystickDirection::RIGHT, input.getJoystickDirection());
    TEST_ASSERT_TRUE(input.wasJoystickMoved());
}

// Test joystick center (no movement)
void test_input_joystick_center(void) {
    Input input;
    input.begin();
    
    // Joystick at center
    mockJoyX = 512;
    mockJoyY = 512;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_EQUAL(JoystickDirection::NONE, input.getJoystickDirection());
    TEST_ASSERT_FALSE(input.wasJoystickMoved());
}

// Test button state reset
void test_input_reset_button_states(void) {
    Input input;
    input.begin();
    
    // Trigger short press
    mockGreenButtonState = LOW;
    mockMillis = 100;
    input.update();
    mockGreenButtonState = HIGH;
    mockMillis = 200;
    input.update();
    
    TEST_ASSERT_TRUE(input.wasGreenButtonShortPress());
    
    // Reset states
    input.resetButtonStates();
    
    // After reset, should not report press again
    TEST_ASSERT_FALSE(input.wasGreenButtonShortPress());
}

// Test no movement when joystick in dead zone
void test_input_joystick_deadzone(void) {
    Input input;
    input.begin();
    
    // Slight movement (within deadzone)
    mockJoyX = 550;
    mockJoyY = 550;
    mockMillis = 100;
    input.update();
    
    TEST_ASSERT_EQUAL(JoystickDirection::NONE, input.getJoystickDirection());
}

// Test debounce behavior
void test_input_debounce(void) {
    Input input;
    input.begin();
    
    // Press button
    mockGreenButtonState = LOW;
    mockMillis = 100;
    input.update();
    
    // Try to update again immediately (should be debounced)
    mockMillis = 105; // Only 5ms passed
    input.update();
    
    // Should still detect press from first update
    TEST_ASSERT_TRUE(input.isGreenButtonPressed());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    
    RUN_TEST(test_input_constructor);
    RUN_TEST(test_input_begin);
    RUN_TEST(test_input_green_button_press);
    RUN_TEST(test_input_green_button_short_press);
    RUN_TEST(test_input_green_button_long_press);
    RUN_TEST(test_input_red_button_press);
    RUN_TEST(test_input_red_button_short_press);
    RUN_TEST(test_input_red_button_long_press);
    RUN_TEST(test_input_joystick_button_press);
    RUN_TEST(test_input_joystick_up);
    RUN_TEST(test_input_joystick_down);
    RUN_TEST(test_input_joystick_left);
    RUN_TEST(test_input_joystick_right);
    RUN_TEST(test_input_joystick_center);
    RUN_TEST(test_input_reset_button_states);
    RUN_TEST(test_input_joystick_deadzone);
    RUN_TEST(test_input_debounce);
    
    UNITY_END();
    
    return 0;
}
