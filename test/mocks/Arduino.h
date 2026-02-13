#ifndef ARDUINO_MOCK_H
#define ARDUINO_MOCK_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

// Arduino types
typedef uint8_t byte;
typedef bool boolean;

// Arduino constants
#define HIGH 0x1
#define LOW  0x0

#define INPUT 0x0
#define OUTPUT 0x1
#define INPUT_PULLUP 0x2

#define PI 3.1415926535897932384626433832795
#define HALF_PI 1.5707963267948966192313216916398
#define TWO_PI 6.283185307179586476925286766559
#define DEG_TO_RAD 0.017453292519943295769236907684886
#define RAD_TO_DEG 57.295779513082320876798154814105

// Pin definitions for testing
#define A0 14
#define A1 15
#define A2 16
#define A3 17

// Mock Arduino functions
#ifdef __cplusplus
extern "C" {
#endif

unsigned long millis(void);
unsigned long micros(void);
void delay(unsigned long ms);
void delayMicroseconds(unsigned int us);

int digitalRead(uint8_t pin);
void digitalWrite(uint8_t pin, uint8_t val);
void pinMode(uint8_t pin, uint8_t mode);

int analogRead(uint8_t pin);
void analogWrite(uint8_t pin, int val);

void tone(uint8_t pin, unsigned int frequency, unsigned long duration);
void noTone(uint8_t pin);

// Random - simplified for tests  
static inline long random_simple(long max) { return max > 0 ? (millis() % max) : 0; }
static inline long random_range(long min, long max) { return min + random_simple(max - min); }
static inline void randomSeed(unsigned long seed) {}
#define random(...) random_simple(__VA_ARGS__)

long map(long x, long in_min, long in_max, long out_min, long out_max);

// Mock Serial
int serial_available(void);
int serial_read(void);
void serial_print(const char* str);
void serial_println(const char* str);
void serial_begin(int baud);

// Mock EEPROM
uint8_t EEPROM_read(int idx);
void EEPROM_write(int idx, uint8_t val);

// Math functions
#define constrain(amt, low, high) ((amt)<(low)?(low):((amt)>(high)?(high):(amt)))
#define radians(deg) ((deg)*DEG_TO_RAD)
#define degrees(rad) ((rad)*RAD_TO_DEG)
#define sq(x) ((x)*(x))

#ifdef __cplusplus
}
#endif

// C++ String class mock
class String {
public:
    char* buffer;
    
    String() { buffer = new char[1]; buffer[0] = '\0'; }
    String(const char* cstr) { 
        buffer = new char[strlen(cstr) + 1]; 
        strcpy(buffer, cstr); 
    }
    ~String() { delete[] buffer; }
    
    const char* c_str() const { return buffer; }
};

#endif // ARDUINO_MOCK_H
