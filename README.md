# Kodiplay Puzzle Game v1

A portable puzzle game device built on ESP32 microcontroller featuring multiple puzzle types with interactive gameplay, statistics tracking, and online/offline puzzle loading capabilities.

![Puzzle Game](https://via.placeholder.com/800x400/4CAF50/FFFFFF?text=Kodiplay+Puzzle+Game)

## 🎮 Features

### Puzzle Types
- **Logic Puzzles**: Fill grid cells to match logical patterns
- **Mirror Puzzles**: Replicate patterns across mirrored grids
- **Counting Puzzles**: Count dots in grid patterns and select correct total
- **Completion Puzzles**: Fill missing parts to reach target numbers
- **Coordinate Puzzles**: Identify coordinates of shapes on coordinate grids

### Gameplay Features
- **Interactive Grid Input**: Navigate 3x3 grids with joystick and fill/unfill cells
- **Multiple Choice**: Quick selection for counting and coordinate puzzles
- **Timer System**: Time-based challenges with difficulty scaling
- **Sound Feedback**: Audio cues for navigation, correct/incorrect answers
- **RGB LED Indicators**: Visual feedback for game states
- **Statistics Tracking**: High scores and game history for each puzzle type

### Technical Features
- **Online/Offline Mode**: Download puzzles from server or use local fallback
- **Persistent Storage**: EEPROM-based statistics and settings
- **Hardware Controls**: Joystick navigation + button input
- **OLED Display**: 128x64 monochrome display with custom UI
- **Modular Architecture**: Clean separation of game logic, UI, and hardware

## 🔧 Hardware Requirements

### Core Components
- **ESP32 Development Board** (ESP32-WROOM-32)
- **0.96" OLED Display** (SSD1306, I2C interface)
- **Analog Joystick Module** (with button)
- **Active Buzzer** (for sound feedback)
- **RGB LED** (common cathode)
- **Power Supply** (5V USB or battery)

### Pin Connections
```
ESP32 Pin | Component       | Description
----------|-----------------|-------------
GPIO 34   | Joystick X-axis | Analog input
GPIO 35   | Joystick Y-axis | Analog input
GPIO 32   | Joystick Button | Digital input (pull-up)
GPIO 25   | Buzzer          | PWM output for sound
GPIO 26   | RGB LED Red     | Digital output
GPIO 27   | RGB LED Green   | Digital output
GPIO 33   | RGB LED Blue    | Digital output
GPIO 21   | OLED SDA        | I2C data
GPIO 22   | OLED SCL        | I2C clock
```

## 🚀 Installation & Setup

### Prerequisites
- [PlatformIO IDE](https://platformio.org/) or VS Code with PlatformIO extension
- ESP32 development board
- Required hardware components (see above)

### Building the Project

1. **Clone or download** this repository
2. **Open in PlatformIO**:
   ```bash
   # If using PlatformIO CLI
   platformio init --board esp32dev --framework arduino
   ```
3. **Install dependencies** (automatically handled by PlatformIO):
   - Adafruit GFX Library
   - Adafruit SSD1306
   - ArduinoJson
4. **Configure WiFi** (optional):
   - Edit `include/config.h`
   - Update `WIFI_SSID` and `WIFI_PASSWORD`
   - Set `ENABLE_ONLINE_PUZZLES` to `true` for online mode
5. **Build and upload**:
   ```bash
   platformio run --target upload
   ```

### Hardware Assembly

1. Connect OLED display to ESP32 I2C pins (SDA: GPIO 21, SCL: GPIO 22)
2. Connect joystick (X: GPIO 34, Y: GPIO 35, Button: GPIO 32)
3. Connect buzzer to GPIO 25
4. Connect RGB LED (R: GPIO 26, G: GPIO 27, B: GPIO 33)
5. Power the ESP32 (USB or external 5V supply)

## 🎯 How to Play

### Basic Controls
- **Joystick**: Navigate menus and grid cells
- **Button Press**: Select menu items, toggle grid cells
- **Button Hold (2s)**: Submit answers in interactive mode

### Game Modes

#### Interactive Grid Puzzles (Logic, Mirror, Completion)
1. Navigate the 3x3 grid using joystick
2. Press button to fill/unfill empty cells
3. Locked cells (marked with X) cannot be modified
4. Hold button for 2 seconds to submit your solution

#### Multiple Choice Puzzles (Counting, Coordinate)
1. Use joystick left/right to select from 4 options
2. Press button to submit your answer

### Difficulty Levels
- **Easy**: More time, fewer puzzles (30s, 5 questions)
- **Medium**: Balanced challenge (20s, 7 questions)
- **Hard**: Fast-paced action (15s, 10 questions)

### Scoring & Statistics
- Earn 1 point per correct answer
- High scores saved for each puzzle type
- Total games played tracked per category
- View statistics from main menu

## 📁 Project Structure

```
kodiplayv1/
├── src/
│   └── main.cpp              # Main game loop and state management
├── include/
│   ├── config.h              # Hardware pins and game constants
│   ├── hardware.h            # Hardware abstraction layer
│   ├── sound.h               # Audio feedback system
│   ├── storage.h             # EEPROM data persistence
│   ├── game_state.h          # Game state management
│   ├── ui.h                  # OLED display interface
│   ├── puzzle_*.h            # Individual puzzle type implementations
│   └── puzzle_loader.h       # Online puzzle loading system
├── lib/                      # PlatformIO libraries
├── docs/                     # Implementation documentation
│   ├── puzzle.json           # Online puzzle database
│   └── *_IMPLEMENTATION.md   # Detailed feature docs
├── platformio.ini            # PlatformIO configuration
└── README.md                 # This file
```

## 🔄 Online/Offline Mode

### Online Mode
- Connects to puzzle server on startup
- Downloads fresh puzzles for enhanced variety
- Requires WiFi configuration in `config.h`
- Falls back to offline mode if connection fails

### Offline Mode
- Uses pre-loaded puzzles from `puzzle_bank.h`
- No internet connection required
- Generates random puzzles if offline bank unavailable

## 🛠️ Development

### Adding New Puzzle Types
1. Create new puzzle header in `include/puzzle_*.h`
2. Implement puzzle generation and validation logic
3. Add game type to `GameType` enum in `game_state.h`
4. Update main game loop in `main.cpp`
5. Add UI rendering in `ui.h`
6. Update statistics storage in `storage.h`

### Customization
- **Timing**: Adjust difficulty timings in `config.h`
- **Audio**: Modify sound frequencies and patterns in `sound.h`
- **Display**: Customize UI elements in `ui.h`
- **Controls**: Fine-tune joystick sensitivity in `hardware.h`

## 📊 Technical Specifications

- **Microcontroller**: ESP32-WROOM-32
- **Display**: 128x64 OLED (SSD1306)
- **Memory**: 512 bytes EEPROM for statistics
- **Power**: 5V USB or 3.3V-5V external supply
- **Communication**: I2C for display, analog/digital for controls
- **Puzzle Database**: JSON-based with HTTPS download support

## 🤝 Contributing

Contributions welcome! Areas for improvement:
- Additional puzzle types
- Enhanced UI/UX
- Power management features
- Bluetooth connectivity
- Custom puzzle creation tools

## 📝 License

This project is developed by Kodibot.id. All rights reserved.

## 🆘 Troubleshooting

### Common Issues
- **No display**: Check OLED connections and I2C pins
- **Unresponsive joystick**: Verify analog pin connections
- **No sound**: Check buzzer wiring and PWM pin
- **WiFi connection fails**: Verify credentials in `config.h`

### Debug Mode
Enable serial debugging by modifying `CORE_DEBUG_LEVEL` in `platformio.ini`

---

**Built with ❤️ by Kodibot.id**

For more information, visit [Kodibot.id](https://kodibot.id) or check the documentation in the `docs/` folder.
