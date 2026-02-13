# Arduino Simple Timer

Multi-functional timer for Arduino UNO with TFT display and intuitive joystick control.

## Description

A convenient timer set with circular progress indicator, supporting 9 presets and custom time. Designed for Arduino UNO with the same hardware as the [arduino_flappybird](https://github.com/yvmster/arduino_flappybird) project.

## Hardware

### Components

- **Arduino UNO** (ATMEGA328P, 16MHz, 2KB RAM, 32KB Flash)
- **Waveshare ILI9486 TFT 3.5"** (320×480 pixels, portrait orientation)
- **Trema Set Shield** (expansion board for modules)
- **3D Joystick** (Trema v2.0) - navigation
- **Green button** (Trema module A0) - select/start
- **Red button** (Trema module A3) - cancel/reset/toggle sound
- **Buzzer/Piezo** (Trema v2.0 D3) - sound effects

### Pinout

#### Joystick
- **X Axis** → A1 (left/right navigation)
- **Y Axis** → A2 (up/down navigation)
- **Button** → D2 (not used)

#### Buttons
- **Green button (A0)**: select preset / start timer / confirm
- **Red button (A3)**:
  - Short press: cancel / reset / stop
  - Long press (500 ms): toggle sound on/off

#### Display (SPI)
- **CS** → D10
- **DC** → D9
- **RST** → D8
- **MOSI** → D11
- **SCK** → D13
- **MISO** → D12
- **VCC** → 5V
- **LED** → 5V
- **GND** → GND

#### Sound
- **Buzzer** → D3 (PWM)

## Features

### Timer Presets

9 preset timers:
1. **1 minute** - for quick tasks
2. **3 minutes** - soft-boiled egg
3. **10 minutes** - short break
4. **15 minutes** - pomodoro technique
5. **30 minutes** - medium break
6. **45 minutes** - workout
7. **1 hour** - long break
8. **2 hours** - long task
9. **Custom** - manual setup up to 9:59:59

### Operating Mode

- **Sequential**: only one active timer at a time
- When starting a new timer - current one pauses
- **No auto-restart**: manual start after completion

### Controls

**Joystick:**
- Up/Down: navigate through preset menu
- Left/Right: in custom timer mode - change digits (hours→minutes→seconds)

**Green button (A0):**
- Select preset / start timer / confirm

**Red button (A3):**
- Short press: cancel current action / reset timer / stop
- Long press (500 ms): toggle sound on/off

**Custom time setup:**
- Joystick left/right: switch between fields (hours, minutes, seconds)
- Joystick up/down: increase/decrease value
- Green button: confirm and start

## UI Design

### Main Screen (preset selection)

```
┌─────────────────────┐
│   SIMPLE TIMER      │
├─────────────────────┤
│  → 1 minute         │
│    3 minutes        │
│    10 minutes       │
│    15 minutes       │
│    ...              │
├─────────────────────┤
│  Sound: [ON]  🔊   │
└─────────────────────┘
```

### Timer Running Screen

```
┌─────────────────────┐
│   15 minutes        │  ← Timer name (18px)
│                     │
│                     │
│                     │
│    ╭───────────╮    │
│    │           │    │
│    │  00:03:45 │    │  ← Time 48px, auto format
│    │           │    │     MM:SS for <1h, HH:MM:SS for ≥1h
│    │ ██████████│    │  ← Circle 200px, line 20px
│    ╰───────────╯    │     Green → Red (last 10s)
│                     │     Gray circle background
├─────────────────────┤
│  [STOP]  [RESET]   │
└─────────────────────┘
```

### Custom Timer Screen

```
┌─────────────────────┐
│   SET TIME          │
│                     │
│    HH  :  MM  :  SS │
│   [00]   [05]  [00] │  ← Selected field highlighted
│                     │
│  ← Joystick: left/right - select field
│  ↑↓ Joystick: +/- value
├─────────────────────┤
│  [START]            │
└─────────────────────┘
```

## Sound Effects

| Event | Type | Description |
|-------|------|-------------|
| Preset selection | Melody | Short confirmation sound |
| Timer start | Melody | Rising tone |
| Pause | Melody | Falling tone |
| Reset | Melody | Double short beep |
| 10 seconds left | Melody | Warning ticks |
| Completion | Melody | Completion melody + screen blink |
| Toggle sound | Signal | Short signal (1000Hz, 30ms) |

**Sound toggle:** long press red button (500 ms)

## Completion Indication

When timer completes:
1. **Sound:** completion melody plays
2. **Visual:** screen blinks 3 times
3. **Indicator:** circle turns fully red
4. **State:** waiting for button press to reset

## Settings Storage

- **Sound:** on/off state saved to EEPROM
- **Save:** on settings change (checked in loop)
- **Load:** on device startup

## Technical Details

### Color Scheme (RGB565)

```cpp
#define COLOR_BACKGROUND    0x0000  // Black
#define COLOR_TEXT          0xFFFF  // White
#define COLOR_PROGRESS_BG   0x4208  // Gray (circle background)
#define COLOR_PROGRESS_RUN  0x07E0  // Green (running)
#define COLOR_PROGRESS_WARN 0xF800  // Red (last 10 sec)
#define COLOR_HIGHLIGHT     0xFFE0  // Yellow (selected item)
```

### Fonts

- **Title:** 18px (timer name)
- **Time:** 48px (center display)
- **Menu:** 16px (preset list)
- **Info:** 12px (hints)

### Performance

- **FPS:** ~10 screen updates per second
- **Update:** partial screen updates (optimization)
- **Polling:** 50 ms for joystick and buttons

### Rendering Optimizations

- Background circle drawn only once
- Progress arc drawn incrementally
- Time updated by erasing old value with background color, then drawing new
- No full-screen clear during timer operation

## Project Structure

```
arduino_simple_timer/
├── include/
│   ├── Config.h              # Constants, pins, colors
│   ├── Display.h             # UI and circular progress rendering
│   ├── Input.h               # Joystick and button handling
│   ├── Sound.h               # Sound effects and melodies
│   ├── Timer.h               # Single timer class
│   └── TimerManager.h        # Timer management and states
├── src/
│   ├── main.cpp              # Entry point
│   ├── Display.cpp           # Graphics implementation
│   ├── Input.cpp             # Input implementation
│   ├── Sound.cpp             # Sound implementation
│   ├── Timer.cpp             # Timer implementation
│   └── TimerManager.cpp      # Manager implementation
├── platformio.ini            # PlatformIO configuration
└── README.md                 # This file
```

## Build and Upload

### Requirements

- **PlatformIO** (recommended) or Arduino IDE
- **Arduino UNO** with connected display, joystick and buttons

### Install PlatformIO

```bash
# Linux/macOS
pip install platformio

# Windows
pip install platformio
```

### Build Project

```bash
# Clone repository
cd arduino_simple_timer

# Build project
pio run

# Upload to Arduino
pio run --target upload

# Serial monitor (for debugging)
pio device monitor
```

### Libraries

Automatically installed via PlatformIO:

- **Adafruit GFX Library** ^1.11.9
- **Adafruit BusIO** ^1.15.0
- **Waveshare ILI9486** ^2.0.1
- **EEPROM** (built-in Arduino library)

## Memory Usage

Project optimized for Arduino UNO:

- **RAM:** 28.3% (580 bytes / 2048)
- **Flash:** 67.4% (21736 bytes / 32256)
- **Status:** ✅ Build successful

### Optimizations

- Partial screen updates (no flickering)
- Minimal global variables usage
- Efficient circle rendering algorithms
- Incremental progress bar updates

## Debug Mode

Enable debug in `include/Config.h`:

```cpp
#define DEBUG_ENABLED true
```

Serial output:
- Initialization info
- Free RAM memory
- State debug messages

## Possible Extensions

- [ ] Recently used timers (history)
- [ ] Repeating timers (cyclic)
- [ ] Custom timer names
- [ ] Dark/light theme
- [ ] Export/import presets
- [ ] Usage statistics

## License

Project created for educational purposes. Use freely for learning and experiments.

## Credits

- Architecture inspired by: [arduino_flappybird](https://github.com/yvmster/arduino_flappybird)
- Libraries: Adafruit Industries, Waveshare

---

**Enjoy using! ⏱️**
