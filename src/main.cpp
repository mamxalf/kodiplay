#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "hardware.h"
#include "sound.h"
#include "storage.h"
#include "game_state.h"
#include "puzzle_logic.h"
#include "puzzle_mirror.h"
#include "puzzle_counting.h"
#include "puzzle_completion.h"
#include "puzzle_coordinate.h"
#include "puzzle_loader.h"
#include "puzzle_bank.h"
#include "ui.h"

// Global variables for interactive grid input
byte userAnswerGrid[3][3] = {{0}};
int cursorRow = 1;
int cursorCol = 1;
bool editMode = true;
unsigned long buttonPressStart = 0;
const unsigned long SUBMIT_HOLD_TIME = 2000; // Hold 2 seconds to submit

// Function prototypes
void handleMenu();
void handleGameSelect();
void handleDifficultySelect();
void handleGameplay();
void handleGameplayInteractive();
void handleGameplayCounting();
void handleFeedback();
void handleGameOver();
void handleStats();
void handleAbout();
void updateTimer();
void checkAnswer();
void checkAnswerInteractive();
void startGame();
void endGame();
bool isJoystickUp();
bool isJoystickDown();
bool isJoystickLeft();
bool isJoystickRight();
void clearUserGrid();
bool compareGrids(byte grid1[3][3], byte grid2[3][3]);
void copyGrid(byte source[3][3], byte dest[3][3]);
void showSplashScreen();
void showLoadingScreen();
void showConnectionStatus(bool online);

void setup() {
    Serial.begin(115200);
    Serial.println("\n\n=== Puzzle Game Starting ===");
    
    // Initialize all components
    Hardware::init();
    Storage::init();
    GameStateManager::init();
    UI::init();
    
    // Show splash (2 seconds)
    showSplashScreen();
    
    // Try to connect online
    showLoadingScreen();
    bool onlineAvailable = PuzzleLoader::init();
    
    // Show connection status
    showConnectionStatus(onlineAvailable);
    
    // Ready!
    UI::showMenu();
    randomSeed(analogRead(36));
    
    Serial.println("=== Setup Complete ===\n");
}

void showSplashScreen() {
    // Using UI helper methods only
    Adafruit_SSD1306* disp = UI::getDisplay();
    disp->clearDisplay();
    disp->setTextSize(2);
    disp->setTextColor(WHITE);
    disp->setCursor(15, 10);
    disp->println("PUZZLE");
    disp->setCursor(15, 30);
    disp->println(" GAME");
    disp->setTextSize(1);
    disp->setCursor(20, 50);
    disp->println("by Kodibot.id");
    disp->display();
    delay(1500);
}

void showLoadingScreen() {
    Adafruit_SSD1306* disp = UI::getDisplay();
    disp->clearDisplay();
    disp->setTextSize(1);
    disp->setCursor(10, 25);
    disp->println("Connecting...");
    disp->display();
}

void showConnectionStatus(bool online) {
    Adafruit_SSD1306* disp = UI::getDisplay();
    disp->clearDisplay();
    disp->setTextSize(1);
    
    if (online) {
        disp->setCursor(20, 20);
        disp->println("Online Mode");
        disp->setCursor(25, 35);
        disp->println("Connected!");
        Sound::playStartup();
    } else {
        disp->setCursor(18, 20);
        disp->println("Offline Mode");
        disp->setCursor(10, 35);
        disp->println("Using local bank");
        Sound::playWarning();
    }
    
    disp->display();
    delay(2000);
}

void loop() {
    GameContext& ctx = GameStateManager::getContext();
    
    switch(GameStateManager::getState()) {
        case STATE_MENU:
            handleMenu();
            break;
            
        case STATE_GAME_SELECT:
            handleGameSelect();
            break;
            
        case STATE_DIFFICULTY:
            handleDifficultySelect();
            break;
            
        case STATE_PLAYING:
            if (GameStateManager::getGameType() == GAME_COUNTING || GameStateManager::getGameType() == GAME_COORDINATE) {
                handleGameplayCounting();  // Counting and Coordinate both use multiple choice
            } else {
                // Logic, Mirror, and Completion all use interactive grid input
                handleGameplayInteractive();
            }
            updateTimer();
            break;
            
        case STATE_FEEDBACK:
            handleFeedback();
            break;
            
        case STATE_GAMEOVER:
            handleGameOver();
            break;
            
        case STATE_STATS:
            handleStats();
            break;
    }
    
    delay(10);
}

void handleMenu() {
    GameContext& ctx = GameStateManager::getContext();
    
    // Update animation
    UI::showMenu();
    
    // Navigation
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        if (isJoystickUp()) {
            ctx.selectedMenuItem = max(0, ctx.selectedMenuItem - 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showMenu();
        }
        else if (isJoystickDown()) {
            ctx.selectedMenuItem = min(2, ctx.selectedMenuItem + 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showMenu();
        }
    }
    
    // Selection
    if (Hardware::isButtonPressed()) {
        Sound::playSelect();
        
        switch(ctx.selectedMenuItem) {
            case 0: // Play Game
                GameStateManager::setState(STATE_GAME_SELECT);
                ctx.selectedMenuItem = 0;
                UI::showGameSelect();
                break;
            case 1: // Statistics
                GameStateManager::setState(STATE_STATS);
                UI::showStats();
                break;
            case 2: // About
                handleAbout();
                break;
        }
    }
}

void handleGameSelect() {
    GameContext& ctx = GameStateManager::getContext();
    
    // Navigation
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        if (isJoystickUp()) {
            ctx.selectedMenuItem = max(0, ctx.selectedMenuItem - 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showGameSelect();
        }
        else if (isJoystickDown()) {
            ctx.selectedMenuItem = min(4, ctx.selectedMenuItem + 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showGameSelect();
        }
    }
    
    // Selection
    if (Hardware::isButtonPressed()) {
        Sound::playSelect();
        
        GameType selectedGame;
        if (ctx.selectedMenuItem == 0) {
            selectedGame = GAME_LOGIC;
        } else if (ctx.selectedMenuItem == 1) {
            selectedGame = GAME_MIRROR;
        } else if (ctx.selectedMenuItem == 2) {
            selectedGame = GAME_COUNTING;
        } else if (ctx.selectedMenuItem == 3) {
            selectedGame = GAME_COMPLETION;
        } else {
            selectedGame = GAME_COORDINATE;
        }
        GameStateManager::setGameType(selectedGame);
        
        GameStateManager::setState(STATE_DIFFICULTY);
        ctx.selectedMenuItem = 0;
        UI::showDifficultySelect();
    }
}

void handleDifficultySelect() {
    GameContext& ctx = GameStateManager::getContext();
    
    // Navigation
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        if (isJoystickUp()) {
            ctx.selectedMenuItem = max(0, ctx.selectedMenuItem - 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showDifficultySelect();
        }
        else if (isJoystickDown()) {
            ctx.selectedMenuItem = min(2, ctx.selectedMenuItem + 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showDifficultySelect();
        }
    }
    
    // Selection
    if (Hardware::isButtonPressed()) {
        Sound::playSelect();
        
        Difficulty selectedDiff = (Difficulty)ctx.selectedMenuItem;
        GameStateManager::setDifficulty(selectedDiff);
        
        startGame();
    }
}

void startGame() {
    GameContext& ctx = GameStateManager::getContext();
    
    GameStateManager::setState(STATE_PLAYING);
    GameStateManager::resetGame();
    
    clearUserGrid();
    editMode = true;
    buttonPressStart = 0;
    
    // Load puzzles (tries online first, then offline)
    if (GameStateManager::getGameType() == GAME_LOGIC) {
        bool loaded = PuzzleLoader::loadLogicPuzzles(
            GameStateManager::getDifficulty(),
            PuzzleLogic::getPuzzleArray(),
            ctx.totalQuestions
        );
        
        if (loaded) {
            PuzzleLogic::setPuzzleCount(ctx.totalQuestions);
        } else {
            // Ultimate fallback: generate random
            Serial.println("Fallback to random generation");
            PuzzleLogic::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        }
        
        UI::showLogicPuzzleInteractive(ctx.currentQuestion);
    } 
    else if (GameStateManager::getGameType() == GAME_MIRROR) {
        // Mirror puzzles use random generation for now
        PuzzleMirror::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        UI::showMirrorPuzzleInteractive(ctx.currentQuestion);
    } 
    else if (GameStateManager::getGameType() == GAME_COUNTING) {
        // Counting puzzles use random generation
        PuzzleCount::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        UI::showCountingPuzzle(ctx.currentQuestion);
    }
    else if (GameStateManager::getGameType() == GAME_COORDINATE) {
        // Coordinate puzzles - try online first, then offline
        bool loaded = PuzzleLoader::loadCoordinatePuzzles(
            GameStateManager::getDifficulty(),
            PuzzleCoordinate::getPuzzleArray(),
            ctx.totalQuestions
        );
        
        if (loaded) {
            PuzzleCoordinate::setPuzzleCount(ctx.totalQuestions);
        } else {
            // Fallback: generate random
            Serial.println("Fallback to random generation for coordinate");
            PuzzleCoordinate::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        }
        
        UI::showCoordinatePuzzle(ctx.currentQuestion);
    }
    else {
        // Completion puzzles - try online first, then offline
        bool loaded = PuzzleLoader::loadCompletionPuzzles(
            GameStateManager::getDifficulty(),
            PuzzleCompletion::getPuzzleArray(),
            ctx.totalQuestions
        );
        
        if (loaded) {
            PuzzleCompletion::setPuzzleCount(ctx.totalQuestions);
        } else {
            // Fallback: generate random
            Serial.println("Fallback to random generation for completion");
            PuzzleCompletion::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        }
        
        UI::showCompletionPuzzleInteractive(ctx.currentQuestion);
    }
    
    Sound::playStartGame();
}

void handleGameplayInteractive() {
    GameContext& ctx = GameStateManager::getContext();
    
    // Check button hold for submit
    if (digitalRead(JOY_BTN) == LOW) {
        if (buttonPressStart == 0) {
            buttonPressStart = millis();
        }
        
        // Check if held long enough
        if (millis() - buttonPressStart >= SUBMIT_HOLD_TIME) {
            buttonPressStart = 0;
            checkAnswerInteractive();
            return;
        }
        
        // Redraw to show progress bar
        if (GameStateManager::getGameType() == GAME_LOGIC) {
            UI::showLogicPuzzleInteractive(ctx.currentQuestion);
        } else if (GameStateManager::getGameType() == GAME_MIRROR) {
            UI::showMirrorPuzzleInteractive(ctx.currentQuestion);
        } else {
            UI::showCompletionPuzzleInteractive(ctx.currentQuestion);
        }
    } else {
        // Button released - check if it was a short press (toggle cell)
        if (buttonPressStart > 0 && millis() - buttonPressStart < SUBMIT_HOLD_TIME) {
            // For completion puzzle, check if cell is locked
            bool canToggle = true;
            if (GameStateManager::getGameType() == GAME_COMPLETION) {
                CompletionPuzzle& puzzle = PuzzleCompletion::getPuzzle(ctx.currentQuestion);
                canToggle = (puzzle.initialGrid[cursorRow][cursorCol] != 1);  // Can't toggle locked cells
            }
            
            if (canToggle) {
                // Toggle current cell
                userAnswerGrid[cursorRow][cursorCol] = !userAnswerGrid[cursorRow][cursorCol];
                Sound::playBeep(NOTE_C4, 50);
            } else {
                // Play error sound for locked cell
                Sound::playWarning();
            }
            
            // Redraw
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzleInteractive(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzleInteractive(ctx.currentQuestion);
            } else {
                UI::showCompletionPuzzleInteractive(ctx.currentQuestion);
            }
        }
        buttonPressStart = 0;
    }
    
    // Navigation with joystick
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        bool moved = false;
        
        if (isJoystickUp()) {
            cursorRow = max(0, cursorRow - 1);
            moved = true;
        }
        else if (isJoystickDown()) {
            cursorRow = min(2, cursorRow + 1);
            moved = true;
        }
        else if (isJoystickLeft()) {
            cursorCol = max(0, cursorCol - 1);
            moved = true;
        }
        else if (isJoystickRight()) {
            cursorCol = min(2, cursorCol + 1);
            moved = true;
        }
        
        if (moved) {
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            
            // Redraw puzzle
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzleInteractive(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzleInteractive(ctx.currentQuestion);
            } else {
                UI::showCompletionPuzzleInteractive(ctx.currentQuestion);
            }
        }
    }
}

void handleGameplayCounting() {
    GameContext& ctx = GameStateManager::getContext();
    
    // Navigation
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        if (isJoystickLeft()) {
            ctx.selectedAnswer = max(0, ctx.selectedAnswer - 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            if (GameStateManager::getGameType() == GAME_COORDINATE) {
                UI::showCoordinatePuzzle(ctx.currentQuestion);
            } else {
                UI::showCountingPuzzle(ctx.currentQuestion);
            }
        }
        else if (isJoystickRight()) {
            ctx.selectedAnswer = min(3, ctx.selectedAnswer + 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            if (GameStateManager::getGameType() == GAME_COORDINATE) {
                UI::showCoordinatePuzzle(ctx.currentQuestion);
            } else {
                UI::showCountingPuzzle(ctx.currentQuestion);
            }
        }
    }
    
    // Submit answer
    if (Hardware::isButtonPressed()) {
        checkAnswer();
    }
}

void updateTimer() {
    GameContext& ctx = GameStateManager::getContext();
    
    unsigned long elapsed = (millis() - ctx.questionStartTime) / 1000;
    ctx.timeRemaining = ctx.timeLimit - elapsed;
    
    if (ctx.timeRemaining <= 0) {
        ctx.timeRemaining = 0;
        ctx.answerCorrect = false;
        GameStateManager::setState(STATE_FEEDBACK);
        Sound::playWrong();
        Hardware::ledRed();
        
        if (GameStateManager::getGameType() == GAME_LOGIC) {
            LogicPuzzle& puzzle = PuzzleLogic::getPuzzle(ctx.currentQuestion);
            UI::showFeedback(false, puzzle.answer);
        } else {
            UI::showFeedback(false, 0);
        }
        
        // Clear grid
        clearUserGrid();
        buttonPressStart = 0;
    }
    
    // Warning beep at 5 seconds
    static int lastWarningTime = -1;
    if (ctx.timeRemaining == 5 && lastWarningTime != 5) {
        Sound::playWarning();
        lastWarningTime = 5;
    }
    if (ctx.timeRemaining != 5) {
        lastWarningTime = -1;
    }
    
    // Redraw if timer changed (but not too often)
    static int lastTime = -1;
    if (ctx.timeRemaining != lastTime) {
        lastTime = ctx.timeRemaining;
        
        // Only redraw if not holding button (to avoid interfering with progress bar)
        if (buttonPressStart == 0) {
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzleInteractive(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzleInteractive(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_COUNTING) {
                UI::showCountingPuzzle(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_COORDINATE) {
                UI::showCoordinatePuzzle(ctx.currentQuestion);
            } else {
                UI::showCompletionPuzzleInteractive(ctx.currentQuestion);
            }
        }
    }
}

void checkAnswerInteractive() {
    GameContext& ctx = GameStateManager::getContext();
    
    bool correct = false;
    int correctAnswer = 0;
    
    if (GameStateManager::getGameType() == GAME_LOGIC) {
        LogicPuzzle& puzzle = PuzzleLogic::getPuzzle(ctx.currentQuestion);
        correct = compareGrids(userAnswerGrid, puzzle.result);
        correctAnswer = puzzle.answer;
    } else if (GameStateManager::getGameType() == GAME_MIRROR) {
        MirrorPuzzle& puzzle = PuzzleMirror::getPuzzle(ctx.currentQuestion);
        correct = compareGrids(userAnswerGrid, puzzle.targetGrid);
    } else if (GameStateManager::getGameType() == GAME_COMPLETION) {
        CompletionPuzzle& puzzle = PuzzleCompletion::getPuzzle(ctx.currentQuestion);
        
        // For completion: merge user grid with locked cells, then compare
        byte mergedGrid[3][3];
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (puzzle.initialGrid[i][j] == 1) {
                    mergedGrid[i][j] = 1;  // Keep locked cells
                } else {
                    mergedGrid[i][j] = userAnswerGrid[i][j];  // Use user input
                }
            }
        }
        
        correct = compareGrids(mergedGrid, puzzle.answerGrid);
        correctAnswer = puzzle.missingCount;
    }
    
    ctx.answerCorrect = correct;
    
    if (correct) {
        ctx.score++;
        Sound::playCorrect();
        Hardware::ledGreen();
    } else {
        Sound::playWrong();
        Hardware::ledRed();
    }
    
    GameStateManager::setState(STATE_FEEDBACK);
    UI::showFeedback(correct, correctAnswer);
    
    // Clear grid for next question
    clearUserGrid();
}

void checkAnswer() {
    GameContext& ctx = GameStateManager::getContext();
    
    bool correct = false;
    int correctAnswer = 0;
    
    // Counting and Coordinate games use multiple choice
    if (GameStateManager::getGameType() == GAME_COUNTING) {
        CountingPuzzle& puzzle = PuzzleCount::getPuzzle(ctx.currentQuestion);
        correctAnswer = puzzle.totalDots;
        int userAnswer = puzzle.options[ctx.selectedAnswer];
        correct = (userAnswer == correctAnswer);
    } else if (GameStateManager::getGameType() == GAME_COORDINATE) {
        CoordinatePuzzle& puzzle = PuzzleCoordinate::getPuzzle(ctx.currentQuestion);
        correct = (ctx.selectedAnswer == puzzle.correctOption);
        // For display, show correct coordinate
        correctAnswer = puzzle.options[puzzle.correctOption].x * 10 + puzzle.options[puzzle.correctOption].y;
    }
    
    ctx.answerCorrect = correct;
    
    if (correct) {
        ctx.score++;
        Sound::playCorrect();
        Hardware::ledGreen();
    } else {
        Sound::playWrong();
        Hardware::ledRed();
    }
    
    GameStateManager::setState(STATE_FEEDBACK);
    UI::showFeedback(correct, correctAnswer);
}

void handleFeedback() {
    static unsigned long feedbackStart = 0;
    GameContext& ctx = GameStateManager::getContext();
    
    if (feedbackStart == 0) {
        feedbackStart = millis();
    }
    
    if (millis() - feedbackStart > FEEDBACK_DURATION || Hardware::isButtonPressed()) {
        feedbackStart = 0;
        Hardware::ledOff();
        
        ctx.currentQuestion++;
        ctx.selectedAnswer = 0;
        ctx.questionStartTime = millis();
        
        // Clear user grid for next question
        clearUserGrid();
        buttonPressStart = 0;
        
        if (ctx.currentQuestion >= ctx.totalQuestions) {
            endGame();
        } else {
            GameStateManager::setState(STATE_PLAYING);
            
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzleInteractive(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzleInteractive(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_COUNTING) {
                UI::showCountingPuzzle(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_COORDINATE) {
                UI::showCoordinatePuzzle(ctx.currentQuestion);
            } else {
                UI::showCompletionPuzzleInteractive(ctx.currentQuestion);
            }
        }
    }
}

void endGame() {
    GameContext& ctx = GameStateManager::getContext();
    GameStateManager::setState(STATE_GAMEOVER);
    
    int highScore = 0;
    bool newHighScore = false;
    
    if (GameStateManager::getGameType() == GAME_LOGIC) {
        Storage::incrementTotalGamesLogic();
        highScore = Storage::getHighScoreLogic();
        
        if (ctx.score > highScore) {
            Storage::setHighScoreLogic(ctx.score);
            highScore = ctx.score;
            newHighScore = true;
        }
    } else if (GameStateManager::getGameType() == GAME_MIRROR) {
        Storage::incrementTotalGamesMirror();
        highScore = Storage::getHighScoreMirror();
        
        if (ctx.score > highScore) {
            Storage::setHighScoreMirror(ctx.score);
            highScore = ctx.score;
            newHighScore = true;
        }
    } else if (GameStateManager::getGameType() == GAME_COUNTING) {
        Storage::incrementTotalGamesCounting();
        highScore = Storage::getHighScoreCounting();
        
        if (ctx.score > highScore) {
            Storage::setHighScoreCounting(ctx.score);
            highScore = ctx.score;
            newHighScore = true;
        }
    } else if (GameStateManager::getGameType() == GAME_COMPLETION) {
        Storage::incrementTotalGamesCompletion();
        highScore = Storage::getHighScoreCompletion();
        
        if (ctx.score > highScore) {
            Storage::setHighScoreCompletion(ctx.score);
            highScore = ctx.score;
            newHighScore = true;
        }
    } else {
        Storage::incrementTotalGamesCoordinate();
        highScore = Storage::getHighScoreCoordinate();
        
        if (ctx.score > highScore) {
            Storage::setHighScoreCoordinate(ctx.score);
            highScore = ctx.score;
            newHighScore = true;
        }
    }
    
    if (newHighScore) {
        Sound::playNewHighScore();
    } else {
        Sound::playGameOver();
    }
    
    UI::showGameOver(ctx.score, ctx.totalQuestions, highScore);
}

void handleGameOver() {
    if (Hardware::isButtonPressed()) {
        Sound::playSelect();
        GameContext& ctx = GameStateManager::getContext();
        GameStateManager::setState(STATE_MENU);
        ctx.selectedMenuItem = 0;
        UI::showMenu();
    }
}

void handleStats() {
    GameContext& ctx = GameStateManager::getContext();

    // Navigation
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        bool updated = false;
        if (isJoystickUp() || isJoystickLeft()) {
            if (ctx.selectedMenuItem > 0) {
                ctx.selectedMenuItem--;
                updated = true;
            }
        }
        else if (isJoystickDown() || isJoystickRight()) {
            if (ctx.selectedMenuItem < 4) {
                ctx.selectedMenuItem++;
                updated = true;
            }
        }

        if (updated) {
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showStats();
        }
    }

    // Selection - return to menu
    if (Hardware::isButtonPressed()) {
        Sound::playSelect();
        GameStateManager::setState(STATE_MENU);
        ctx.selectedMenuItem = 0;
        UI::showMenu();
    }
}

void handleAbout() {
    UI::showAbout();
    
    delay(100);
    while(digitalRead(JOY_BTN) == HIGH) {
        delay(10);
    }
    delay(300);
    
    GameStateManager::setState(STATE_MENU);
    UI::showMenu();
}

// Helper functions
void clearUserGrid() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            userAnswerGrid[i][j] = 0;
        }
    }
    cursorRow = 1;
    cursorCol = 1;
}

bool compareGrids(byte grid1[3][3], byte grid2[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid1[i][j] != grid2[i][j]) {
                return false;
            }
        }
    }
    return true;
}

void copyGrid(byte source[3][3], byte dest[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            dest[i][j] = source[i][j];
        }
    }
}

// Joystick helper functions
bool isJoystickUp() {
    return Hardware::readJoystickY() < JOY_THRESHOLD_LOW;
}

bool isJoystickDown() {
    return Hardware::readJoystickY() > JOY_THRESHOLD_HIGH;
}

bool isJoystickLeft() {
    return Hardware::readJoystickX() < JOY_THRESHOLD_LOW;
}

bool isJoystickRight() {
    return Hardware::readJoystickX() > JOY_THRESHOLD_HIGH;
}