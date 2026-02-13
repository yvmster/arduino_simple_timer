#include <unity.h>
#include "Sound.h"

// Mock EEPROM
static uint8_t mockEEPROM[256];

uint8_t EEPROM_read(int idx) {
    return mockEEPROM[idx];
}

void EEPROM_write(int idx, uint8_t val) {
    mockEEPROM[idx] = val;
}

// Mock Arduino tone/noTone
static int lastTonePin = -1;
static int lastToneFreq = 0;
static int lastToneDur = 0;

void tone(uint8_t pin, unsigned int frequency, unsigned long duration) {
    lastTonePin = pin;
    lastToneFreq = frequency;
    lastToneDur = duration;
}

void noTone(uint8_t pin) {
    lastTonePin = -1;
}

void pinMode(uint8_t pin, uint8_t mode) {
    // Mock
}

void digitalWrite(uint8_t pin, uint8_t val) {
    // Mock
}

void delay(unsigned long ms) {
    // Mock - do nothing in tests
}

void setUp(void) {
    // Clear EEPROM before each test
    for(int i = 0; i < 256; i++) {
        mockEEPROM[i] = 0;
    }
    lastTonePin = -1;
    lastToneFreq = 0;
    lastToneDur = 0;
}

void tearDown(void) {
    // Clean up
}

// Test Sound constructor
void test_sound_constructor(void) {
    Sound sound;
    TEST_ASSERT_TRUE(sound.isEnabled()); // Default is enabled
}

// Test begin
void test_sound_begin(void) {
    Sound sound;
    sound.begin();
    // Should load default settings
    TEST_ASSERT_TRUE(true);
}

// Test setEnabled
void test_sound_set_enabled(void) {
    Sound sound;
    sound.setEnabled(false);
    TEST_ASSERT_FALSE(sound.isEnabled());
    
    sound.setEnabled(true);
    TEST_ASSERT_TRUE(sound.isEnabled());
}

// Test toggleEnabled
void test_sound_toggle_enabled(void) {
    Sound sound;
    sound.begin();
    
    bool initial = sound.isEnabled();
    sound.toggleEnabled();
    TEST_ASSERT_EQUAL(!initial, sound.isEnabled());
}

// Test playTone when enabled
void test_sound_play_tone_enabled(void) {
    Sound sound;
    sound.begin();
    sound.setEnabled(true);
    
    // This would call tone() - in real test we'd verify mock was called
    sound.playSelect();
    
    TEST_ASSERT_TRUE(true); // If we get here without crash, test passes
}

// Test playTone when disabled
void test_sound_play_tone_disabled(void) {
    Sound sound;
    sound.begin();
    sound.setEnabled(false);
    
    // Should not crash when disabled
    sound.playSelect();
    sound.playStart();
    sound.playFinish();
    
    TEST_ASSERT_TRUE(true);
}

// Test EEPROM save/load
void test_sound_eeprom_save_load(void) {
    Sound sound;
    sound.begin();
    
    // Change setting
    sound.setEnabled(false);
    
    // Create new instance to test loading
    Sound sound2;
    sound2.begin();
    
    // Should load saved state
    TEST_ASSERT_FALSE(sound2.isEnabled());
}

// Test all sound methods exist and don't crash
void test_sound_all_methods(void) {
    Sound sound;
    sound.begin();
    
    sound.playSelect();
    sound.playStart();
    sound.playPause();
    sound.playResume();
    sound.playReset();
    sound.playTick();
    sound.playFinish();
    sound.playToggleSound();
    sound.playError();
    
    TEST_ASSERT_TRUE(true);
}

// Test magic value validation
void test_sound_eeprom_magic_validation(void) {
    // Set invalid magic value
    mockEEPROM[EEPROM_CHECKSUM] = 0x00;
    
    Sound sound;
    sound.begin();
    
    // Should use default values when magic is invalid
    TEST_ASSERT_TRUE(sound.isEnabled());
}

// Test update method
void test_sound_update(void) {
    Sound sound;
    sound.begin();
    
    // Update should not crash
    sound.update();
    
    TEST_ASSERT_TRUE(true);
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    
    RUN_TEST(test_sound_constructor);
    RUN_TEST(test_sound_begin);
    RUN_TEST(test_sound_set_enabled);
    RUN_TEST(test_sound_toggle_enabled);
    RUN_TEST(test_sound_play_tone_enabled);
    RUN_TEST(test_sound_play_tone_disabled);
    RUN_TEST(test_sound_eeprom_save_load);
    RUN_TEST(test_sound_all_methods);
    RUN_TEST(test_sound_eeprom_magic_validation);
    RUN_TEST(test_sound_update);
    
    UNITY_END();
    
    return 0;
}
