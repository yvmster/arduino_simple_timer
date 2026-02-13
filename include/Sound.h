#ifndef SOUND_H
#define SOUND_H

#include "Config.h"

// Melody note structure
struct Note {
    uint16_t frequency;
    uint16_t duration;
};

class Sound {
private:
    bool enabled;
    uint8_t volume;
    
    void playTone(uint16_t frequency, uint16_t duration);
    void playMelody(const Note* melody, uint8_t noteCount);
    
public:
    Sound();
    
    void begin();
    void update();
    
    // Settings
    void setEnabled(bool state);
    bool isEnabled() const { return enabled; }
    void toggleEnabled();
    
    // Load/save from EEPROM
    void loadSettings();
    void saveSettings();
    
    // Individual sounds
    void playSelect();          // Menu selection
    void playStart();           // Timer start
    void playPause();           // Timer pause
    void playResume();          // Timer resume
    void playReset();           // Timer reset
    void playTick();            // Warning ticks (10 sec)
    void playFinish();          // Timer finished
    void playToggleSound();     // Toggle sound on/off
    void playError();           // Invalid action
};

#endif // SOUND_H
