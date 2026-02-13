#include "Sound.h"
#include <EEPROM.h>

// Melodies
const Note MELODY_START[] = {
    {600, 100},
    {800, 100},
    {1000, 150}
};

const Note MELODY_PAUSE[] = {
    {800, 100},
    {600, 150}
};

const Note MELODY_RESUME[] = {
    {600, 100},
    {800, 150}
};

const Note MELODY_RESET[] = {
    {500, 50},
    {500, 50}
};

const Note MELODY_FINISH[] = {
    {800, 200},
    {600, 200},
    {1000, 400}
};

const Note MELODY_ERROR[] = {
    {300, 100},
    {300, 100},
    {300, 200}
};

const Note MELODY_SELECT[] = {
    {1000, 30}
};

const Note MELODY_TOGGLE[] = {
    {1200, 30}
};

Sound::Sound() : enabled(SOUND_ENABLED_DEFAULT), volume(100) {
}

void Sound::begin() {
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);
    loadSettings();
}

void Sound::update() {
    // Currently no continuous updates needed
}

void Sound::playTone(uint16_t frequency, uint16_t duration) {
    if (!enabled) return;
    
    tone(PIN_BUZZER, frequency, duration);
    delay(duration);
    noTone(PIN_BUZZER);
}

void Sound::playMelody(const Note* melody, uint8_t noteCount) {
    if (!enabled) return;
    
    for (uint8_t i = 0; i < noteCount; i++) {
        playTone(melody[i].frequency, melody[i].duration);
        if (i < noteCount - 1) {
            delay(20); // Small gap between notes
        }
    }
}

void Sound::setEnabled(bool state) {
    enabled = state;
    saveSettings();
}

void Sound::toggleEnabled() {
    enabled = !enabled;
    if (enabled) {
        playToggleSound();
    }
    saveSettings();
}

void Sound::loadSettings() {
    uint8_t magic = EEPROM.read(EEPROM_CHECKSUM);
    if (magic == EEPROM_MAGIC_VALUE) {
        enabled = EEPROM.read(EEPROM_SOUND_ENABLED);
    } else {
        // First run - save defaults
        enabled = SOUND_ENABLED_DEFAULT;
        saveSettings();
    }
}

void Sound::saveSettings() {
    EEPROM.write(EEPROM_SOUND_ENABLED, enabled);
    EEPROM.write(EEPROM_CHECKSUM, EEPROM_MAGIC_VALUE);
}

void Sound::playSelect() {
    playMelody(MELODY_SELECT, 1);
}

void Sound::playStart() {
    playMelody(MELODY_START, 3);
}

void Sound::playPause() {
    playMelody(MELODY_PAUSE, 2);
}

void Sound::playResume() {
    playMelody(MELODY_RESUME, 2);
}

void Sound::playReset() {
    playMelody(MELODY_RESET, 2);
}

void Sound::playTick() {
    if (enabled) {
        tone(PIN_BUZZER, 1000, 50);
    }
}

void Sound::playFinish() {
    playMelody(MELODY_FINISH, 3);
}

void Sound::playToggleSound() {
    playMelody(MELODY_TOGGLE, 1);
}

void Sound::playError() {
    playMelody(MELODY_ERROR, 3);
}
