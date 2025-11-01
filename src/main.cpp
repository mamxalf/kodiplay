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
#include "ui.h"

// Function prototypes
void handleMenu();
void handleGameSelect();
void handleDifficultySelect();
void handleGameplay();
void handleFeedback();
void handleGameOver();
void handleStats();
void handleAbout();
void updateTimer();
void checkAnswer();
void startGame();
void endGame();
bool isJoystickUp();
bool isJoystickDown();
bool isJoystickLeft();
bool isJoystickRight();

void setup() {
    Serial.begin(115200);
    Serial.println("Puzzle Game Starting...");
    
    // Initialize hardware
    Hardware::init();
    
    // Initialize storage
    Storage::init();
    
    // Initialize game state
    GameStateManager::init();
    
    // Initialize UI
    UI::init();
    
    // Play startup sound
    Sound::playStartup();
    
    // Show initial menu
    UI::showMenu();
    
    // Random seed
    randomSeed(analogRead(36));
    
    Serial.println("Setup complete!");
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
            handleGameplay();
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
                ctx.selectedMenuItem = 0; // Reset selection to first item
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
            ctx.selectedMenuItem = min(2, ctx.selectedMenuItem + 1);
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
        } else {
            selectedGame = GAME_COUNTING;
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
    
// Generate puzzles based on game type
    if (GameStateManager::getGameType() == GAME_LOGIC) {
        PuzzleLogic::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        UI::showLogicPuzzle(ctx.currentQuestion);
    } else if (GameStateManager::getGameType() == GAME_MIRROR) {
        PuzzleMirror::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        UI::showMirrorPuzzle(ctx.currentQuestion);
    } else {
        PuzzleCount::generatePuzzles(ctx.totalQuestions, GameStateManager::getDifficulty());
        UI::showCountingPuzzle(ctx.currentQuestion);
    }
    
    Sound::playStartGame();
}

void handleGameplay() {
    GameContext& ctx = GameStateManager::getContext();
    
    // Navigation
    if (millis() - ctx.lastMoveTime > MOVE_DELAY) {
        if (isJoystickLeft()) {
            ctx.selectedAnswer = max(0, ctx.selectedAnswer - 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzle(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzle(ctx.currentQuestion);
            } else {
                UI::showCountingPuzzle(ctx.currentQuestion);
            }
        }
        else if (isJoystickRight()) {
            ctx.selectedAnswer = min(3, ctx.selectedAnswer + 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzle(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzle(ctx.currentQuestion);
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
    
    // Redraw if timer changed
    static int lastTime = -1;
    if (ctx.timeRemaining != lastTime) {
        lastTime = ctx.timeRemaining;
        if (GameStateManager::getGameType() == GAME_LOGIC) {
            UI::showLogicPuzzle(ctx.currentQuestion);
        } else if (GameStateManager::getGameType() == GAME_MIRROR) {
            UI::showMirrorPuzzle(ctx.currentQuestion);
        } else {
            UI::showCountingPuzzle(ctx.currentQuestion);
        }
    }
}

void checkAnswer() {
    GameContext& ctx = GameStateManager::getContext();
    
    bool correct = false;
    int correctAnswer = 0;
    
    if (GameStateManager::getGameType() == GAME_LOGIC) {
        LogicPuzzle& puzzle = PuzzleLogic::getPuzzle(ctx.currentQuestion);
        correctAnswer = puzzle.answer;
        
        int offset = (ctx.difficulty == HARD) ? ctx.selectedAnswer - 2 : ctx.selectedAnswer - 1;
        int userAnswer = correctAnswer + offset;
        if (userAnswer < 0) userAnswer = 0;
        if (userAnswer > 9) userAnswer = 9;
        
        correct = (userAnswer == correctAnswer);
    } else if (GameStateManager::getGameType() == GAME_MIRROR) {
        MirrorPuzzle& puzzle = PuzzleMirror::getPuzzle(ctx.currentQuestion);
        MirrorType userChoice = puzzle.options[ctx.selectedAnswer];
        correct = (userChoice == puzzle.correctAnswer);
    } else {
        CountingPuzzle& puzzle = PuzzleCount::getPuzzle(ctx.currentQuestion);
        correctAnswer = puzzle.totalDots;
        int userAnswer = puzzle.options[ctx.selectedAnswer];
        correct = (userAnswer == correctAnswer);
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
        
        if (ctx.currentQuestion >= ctx.totalQuestions) {
            endGame();
        } else {
            GameStateManager::setState(STATE_PLAYING);
            
            if (GameStateManager::getGameType() == GAME_LOGIC) {
                UI::showLogicPuzzle(ctx.currentQuestion);
            } else if (GameStateManager::getGameType() == GAME_MIRROR) {
                UI::showMirrorPuzzle(ctx.currentQuestion);
            } else {
                UI::showCountingPuzzle(ctx.currentQuestion);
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
    } else {
        Storage::incrementTotalGamesCounting();
        highScore = Storage::getHighScoreCounting();
        
        if (ctx.score > highScore) {
            Storage::setHighScoreCounting(ctx.score);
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
        if (isJoystickUp()) {
            ctx.selectedMenuItem = max(0, ctx.selectedMenuItem - 1);
            Sound::playNavigation();
            ctx.lastMoveTime = millis();
            UI::showStats();
        }
        else if (isJoystickDown()) {
            ctx.selectedMenuItem = min(2, ctx.selectedMenuItem + 1);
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
