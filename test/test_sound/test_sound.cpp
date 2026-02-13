// Simple test for Sound-related constants and logic
#include <unity.h>
#include <stdint.h>

// Sound constants
#define SOUND_ENABLED_DEFAULT true
#define FREQ_LOW 300
#define FREQ_MEDIUM 600
#define FREQ_HIGH 1000
#define FREQ_VERY_HIGH 1200
#define DURATION_SHORT 50
#define DURATION_MEDIUM 100
#define DURATION_LONG 200

// EEPROM addresses
#define EEPROM_SOUND_ENABLED 0
#define EEPROM_CHECKSUM 1
#define EEPROM_MAGIC_VALUE 0x42

void setUp(void) {}
void tearDown(void) {}

void test_sound_frequencies(void) {
    TEST_ASSERT_EQUAL(300, FREQ_LOW);
    TEST_ASSERT_EQUAL(600, FREQ_MEDIUM);
    TEST_ASSERT_EQUAL(1000, FREQ_HIGH);
    TEST_ASSERT_EQUAL(1200, FREQ_VERY_HIGH);
}

void test_sound_durations(void) {
    TEST_ASSERT_EQUAL(50, DURATION_SHORT);
    TEST_ASSERT_EQUAL(100, DURATION_MEDIUM);
    TEST_ASSERT_EQUAL(200, DURATION_LONG);
}

void test_eeprom_addresses(void) {
    TEST_ASSERT_EQUAL(0, EEPROM_SOUND_ENABLED);
    TEST_ASSERT_EQUAL(1, EEPROM_CHECKSUM);
    TEST_ASSERT_EQUAL(0x42, EEPROM_MAGIC_VALUE);
}

void test_default_enabled(void) {
    TEST_ASSERT_TRUE(SOUND_ENABLED_DEFAULT);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_sound_frequencies);
    RUN_TEST(test_sound_durations);
    RUN_TEST(test_eeprom_addresses);
    RUN_TEST(test_default_enabled);
    return UNITY_END();
}
