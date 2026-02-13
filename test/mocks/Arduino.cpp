#include "Arduino.h"
#include <stdlib.h>
#include <time.h>

// Global state for mocks
static unsigned long mock_millis = 0;
static int mock_digital_pins[20] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, 
                                     HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH,
                                     HIGH, HIGH, HIGH, HIGH};
static int mock_analog_pins[8] = {512, 512, 512, 512, 512, 512, 512, 512};
static uint8_t mock_eeprom[256];

// Time functions
unsigned long millis(void) {
    return mock_millis;
}

unsigned long micros(void) {
    return mock_millis * 1000;
}

void delay(unsigned long ms) {
    mock_millis += ms;
}

void delayMicroseconds(unsigned int us) {
    mock_millis += us / 1000;
}

// Digital I/O
int digitalRead(uint8_t pin) {
    if (pin < 20) return mock_digital_pins[pin];
    return HIGH;
}

void digitalWrite(uint8_t pin, uint8_t val) {
    if (pin < 20) mock_digital_pins[pin] = val;
}

void pinMode(uint8_t pin, uint8_t mode) {
    // Mock - just track that it was called
}

// Analog I/O
int analogRead(uint8_t pin) {
    if (pin >= A0 && pin <= A3) return mock_analog_pins[pin - A0];
    if (pin < 8) return mock_analog_pins[pin];
    return 512;
}

void analogWrite(uint8_t pin, int val) {
    // Mock - PWM not needed for tests
}

// Tone
void tone(uint8_t pin, unsigned int frequency, unsigned long duration) {
    // Mock - just track that it was called
}

void noTone(uint8_t pin) {
    // Mock
}

// Random
static unsigned long random_seed = 1;

long arduino_random_max(long max) {
    return arduino_random_range(0, max);
}

long arduino_random_range(long min, long max) {
    if (min >= max) return min;
    random_seed = random_seed * 1103515245 + 12345;
    return min + (random_seed % (max - min));
}

void randomSeed(unsigned long seed) {
    random_seed = seed;
}

// Math
long map(long x, long in_min, long in_max, long out_min, long out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Serial
static char serial_buffer[1024];
static int serial_pos = 0;

int serial_available(void) { return 0; }
int serial_read(void) { return -1; }

void serial_print(const char* str) {
    printf("%s", str);
}

void serial_println(const char* str) {
    printf("%s\n", str);
}

void serial_begin(int baud) {
    serial_pos = 0;
}

// EEPROM
uint8_t EEPROM_read(int idx) {
    if (idx >= 0 && idx < 256) return mock_eeprom[idx];
    return 0;
}

void EEPROM_write(int idx, uint8_t val) {
    if (idx >= 0 && idx < 256) mock_eeprom[idx] = val;
}

// Test helper functions
void set_mock_millis(unsigned long ms) {
    mock_millis = ms;
}

void set_mock_digital_pin(uint8_t pin, int value) {
    if (pin < 20) mock_digital_pins[pin] = value;
}

void set_mock_analog_pin(uint8_t pin, int value) {
    if (pin >= A0 && pin <= A3) mock_analog_pins[pin - A0] = value;
    else if (pin < 8) mock_analog_pins[pin] = value;
}

void clear_mock_eeprom(void) {
    for(int i = 0; i < 256; i++) mock_eeprom[i] = 0;
}
