#ifndef CONFIG_H
#define CONFIG_H

// ============ DISPLAY SETTINGS ============
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

// ============ PIN DEFINITIONS ============
// Joystick
#define JOY_X 34
#define JOY_Y 35
#define JOY_BTN 32

// Sound & LED
#define BUZZER_PIN 25
#define LED_R 26
#define LED_G 27
#define LED_B 33

// ============ TIMING CONSTANTS ============
#define MOVE_DELAY 200
#define BUTTON_DELAY 300
#define FEEDBACK_DURATION 2000
#define ANIM_INTERVAL 500

// ============ GAME SETTINGS ============
// Difficulty settings
#define EASY_PUZZLES 5
#define EASY_TIME 30
#define MEDIUM_PUZZLES 7
#define MEDIUM_TIME 20
#define HARD_PUZZLES 10
#define HARD_TIME 15

// Grid settings
#define GRID_SIZE 3
#define CELL_SIZE 6
#define MAX_ANSWER_OPTIONS 4
#define MAX_PUZZLES 15

// ============ EEPROM SETTINGS ============
#define EEPROM_SIZE 512
#define HIGH_SCORE_LOGIC_ADDR 0
#define HIGH_SCORE_MIRROR_ADDR 4
#define HIGH_SCORE_COUNTING_ADDR 8
#define HIGH_SCORE_COMPLETION_ADDR 12
#define HIGH_SCORE_COORDINATE_ADDR 16
#define TOTAL_GAMES_LOGIC_ADDR 20
#define TOTAL_GAMES_MIRROR_ADDR 24
#define TOTAL_GAMES_COUNTING_ADDR 28
#define TOTAL_GAMES_COMPLETION_ADDR 32
#define TOTAL_GAMES_COORDINATE_ADDR 36

// ============ JOYSTICK THRESHOLDS ============
#define JOY_THRESHOLD_LOW 1000
#define JOY_THRESHOLD_HIGH 3000
#define JOY_CENTER_MIN 1500
#define JOY_CENTER_MAX 2500

// ============ SOUND FREQUENCIES ============
#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523

// ============ WIFI SETTINGS ============
#define WIFI_SSID "samsung"
#define WIFI_PASSWORD "punyain4s"
#define WIFI_TIMEOUT_MS 10000  // 10 seconds timeout

// ============ PUZZLE SERVER ============
#define PUZZLE_SERVER_URL "https://gist.githubusercontent.com/mamxalf/ade92868054cf1159dc5732de7a27e1d/raw/cc35d7ca419609a6f875c4a158902fcb65058767/puzzles.json"
#define ENABLE_ONLINE_PUZZLES true  // Set false to force offline mode
#define DOWNLOAD_TIMEOUT_MS 15000   // 15 seconds timeout

#endif // CONFIG_H
