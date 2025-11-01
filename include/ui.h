#ifndef UI_H
#define UI_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "game_state.h"
#include "puzzle_logic.h"
#include "puzzle_mirror.h"
#include "puzzle_counting.h"

class UI {
public:
    static void init();
    static void update();
    
    // Screen rendering
    static void showMenu();
    static void showGameSelect();
    static void showDifficultySelect();
    static void showLogicPuzzle(int questionNum);
    static void showMirrorPuzzle(int questionNum);
    static void showCountingPuzzle(int questionNum);
    static void showFeedback(bool correct, int correctAnswer);
    static void showGameOver(int score, int total, int highScore);
    static void showStats();
    static void showAbout();
    
    // Helper functions
    static void drawGrid(int x, int y, int cellSize, byte grid[GRID_SIZE][GRID_SIZE]);
    static void drawCenteredText(const char* text, int y, int textSize = 1);
    static void drawMenuItem(const char* text, int y, bool selected);
    
private:
    static Adafruit_SSD1306* display;
};

// Static variable definition
Adafruit_SSD1306* UI::display = nullptr;

void UI::init() {
    display = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
    
    if(!display->begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;);
    }
    
    display->clearDisplay();
    display->display();
}

void UI::update() {
    display->display();
}

void UI::showMenu() {
    display->clearDisplay();
    
    // Animated title
    GameContext& ctx = GameStateManager::getContext();
    if (millis() - ctx.lastAnimTime > ANIM_INTERVAL) {
        ctx.animFrame = !ctx.animFrame;
        ctx.lastAnimTime = millis();
    }
    
    display->setTextSize(2);
    display->setTextColor(WHITE);
    display->setCursor(15, 5);
    if (ctx.animFrame) {
        display->println("*PUZZLE*");
    } else {
        display->println(" PUZZLE ");
    }
    
    display->setTextSize(1);
    
    // Menu items
    const char* menuItems[] = {"Play Game", "Statistics", "About"};
    
    for (int i = 0; i < 3; i++) {
        drawMenuItem(menuItems[i], 28 + i * 12, i == ctx.selectedMenuItem);
    }
    
    update();
}

void UI::showGameSelect() {
    display->clearDisplay();
    display->setTextSize(1);
    drawCenteredText("Select Game Type", 5);
    
    GameContext& ctx = GameStateManager::getContext();
    const char* gameTypes[] = {"Logic Puzzle", "Mirror Puzzle", "Count Puzzle"};
    
    for (int i = 0; i < 3; i++) {
        drawMenuItem(gameTypes[i], 22 + i * 12, i == ctx.selectedMenuItem);
    }
    
    update();
}

void UI::showDifficultySelect() {
    display->clearDisplay();
    display->setTextSize(1);
    drawCenteredText("Select Difficulty", 5);
    
    GameContext& ctx = GameStateManager::getContext();
    const char* diffNames[] = {"Easy (30s)", "Medium (20s)", "Hard (15s)"};
    
    for (int i = 0; i < 3; i++) {
        drawMenuItem(diffNames[i], 25 + i * 12, i == ctx.selectedMenuItem);
    }
    
    update();
}

void UI::showLogicPuzzle(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    LogicPuzzle& puzzle = PuzzleLogic::getPuzzle(questionNum);
    
    // Header with timer
    display->setTextSize(1);
    display->setCursor(0, 0);
    display->print("Q");
    display->print(questionNum + 1);
    display->print("/");
    display->print(ctx.totalQuestions);
    
    display->setCursor(50, 0);
    display->print("Time:");
    display->print(ctx.timeRemaining);
    display->print("s");
    
    display->setCursor(105, 0);
    display->print("S:");
    display->print(ctx.score);
    
    // Draw grids
    int startY = 12;
    
    drawGrid(5, startY, CELL_SIZE, puzzle.grid1);
    
    display->setTextSize(1);
    display->setCursor(28, startY + 6);
    display->print(puzzle.operation);
    
    drawGrid(35, startY, CELL_SIZE, puzzle.grid2);
    
    display->setCursor(58, startY + 6);
    display->print("=");
    
    drawGrid(65, startY, CELL_SIZE, puzzle.result);
    
    display->setCursor(88, startY + 6);
    display->print("=");
    
    display->setCursor(98, startY + 6);
    display->print("?");
    
    // Answer options
    display->setCursor(0, 42);
    display->print("Answer:");
    
    int answerY = 52;
    for (int i = 0; i < 4; i++) {
        int offset = (ctx.difficulty == HARD) ? i - 2 : i - 1;
        int answerValue = puzzle.answer + offset;
        if (answerValue < 0) answerValue = 0;
        if (answerValue > 9) answerValue = 9;
        
        int x = 10 + i * 28;
        
        if (i == ctx.selectedAnswer) {
            display->fillRect(x - 2, answerY - 2, 20, 12, WHITE);
            display->setTextColor(BLACK);
        } else {
            display->drawRect(x - 2, answerY - 2, 20, 12, WHITE);
            display->setTextColor(WHITE);
        }
        
        display->setCursor(x + 4, answerY);
        display->print(answerValue);
        display->setTextColor(WHITE);
    }
    
    update();
}

void UI::showMirrorPuzzle(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    MirrorPuzzle& puzzle = PuzzleMirror::getPuzzle(questionNum);
    
    // Header with timer
    display->setTextSize(1);
    display->setCursor(0, 0);
    display->print("Q");
    display->print(questionNum + 1);
    display->print("/");
    display->print(ctx.totalQuestions);
    
    display->setCursor(55, 0);
    display->print("T:");
    display->print(ctx.timeRemaining);
    display->print("s");
    
    display->setCursor(100, 0);
    display->print("S:");
    display->print(ctx.score);
    
    // Draw source and target grids
    int gridSize = 8;  // Slightly larger for better visibility
    int startY = 12;
    
    // Source grid (left)
    display->setCursor(5, startY);
    display->print("Source:");
    drawGrid(10, startY + 10, gridSize, puzzle.sourceGrid);
    
    // Arrow
    display->setCursor(48, startY + 16);
    display->print("->");
    
    // Target grid (right)
    display->setCursor(70, startY);
    display->print("Target:");
    drawGrid(75, startY + 10, gridSize, puzzle.targetGrid);
    
    // Question
    display->setCursor(5, 45);
    display->print("Type?");
    
    // Answer options (show letters only due to space)
    int answerY = 55;
    const char* labels[] = {"A", "B", "C", "D"};
    
    for (int i = 0; i < 4; i++) {
        int x = 5 + i * 30;
        
        if (i == ctx.selectedAnswer) {
            display->fillRect(x - 2, answerY - 2, 24, 10, WHITE);
            display->setTextColor(BLACK);
        } else {
            display->drawRect(x - 2, answerY - 2, 24, 10, WHITE);
            display->setTextColor(WHITE);
        }
        
        display->setCursor(x + 2, answerY);
        display->print(labels[i]);
        display->print(":");
        
        // Show first 3 chars of type name
        const char* typeName = PuzzleMirror::getMirrorTypeName(puzzle.options[i]);
        char shortName[4];
        strncpy(shortName, typeName, 3);
        shortName[3] = '\0';
        display->print(shortName);
        
        display->setTextColor(WHITE);
    }
    
    update();
}

void UI::showFeedback(bool correct, int correctAnswer) {
    display->clearDisplay();
    display->setTextSize(2);
    
    if (correct) {
        display->setCursor(20, 15);
        display->println("CORRECT!");
        display->setTextSize(1);
        display->setCursor(30, 40);
        display->print("+1 Point!");
    } else {
        display->setCursor(30, 15);
        display->println("WRONG!");
        display->setTextSize(1);
        
        GameContext& ctx = GameStateManager::getContext();
        if (ctx.gameType == GAME_LOGIC) {
            display->setCursor(25, 35);
            display->print("Answer: ");
            display->print(correctAnswer);
        } else {
            display->setCursor(10, 35);
            display->print("Correct: ");
            MirrorPuzzle& puzzle = PuzzleMirror::getPuzzle(ctx.currentQuestion);
            display->print(PuzzleMirror::getMirrorTypeName(puzzle.correctAnswer));
        }
    }
    
    display->setCursor(10, 55);
    display->print("Next in 2 sec...");
    
    update();
}

void UI::showGameOver(int score, int total, int highScore) {
    display->clearDisplay();
    display->setTextSize(2);
    display->setCursor(10, 5);
    display->println("GAME");
    display->println(" OVER!");
    
    display->setTextSize(1);
    display->setCursor(20, 35);
    display->print("Score: ");
    display->print(score);
    display->print("/");
    display->print(total);
    
    display->setCursor(10, 48);
    display->print("High Score: ");
    display->print(highScore);
    
    display->setCursor(10, 58);
    display->println("Press to continue");
    
    update();
}

void UI::showStats() {
    display->clearDisplay();
    display->setTextSize(1);
    drawCenteredText("STATISTICS", 5);

    GameContext& ctx = GameStateManager::getContext();

    // Define the statistics items
    const char* gameNames[] = {"Logic Puzzle", "Mirror Puzzle", "Count Puzzle"};
    int highScores[] = {
        Storage::getHighScoreLogic(),
        Storage::getHighScoreMirror(),
        Storage::getHighScoreCounting()
    };
    int gamesPlayed[] = {
        Storage::getTotalGamesLogic(),
        Storage::getTotalGamesMirror(),
        Storage::getTotalGamesCounting()
    };

    // Display each game's statistics
    int yPos = 20;
    for (int i = 0; i < 3; i++) {
        // Highlight selected item
        if (i == ctx.selectedMenuItem) {
            display->fillRect(5, yPos - 2, 118, 22, WHITE);
            display->setTextColor(BLACK);
        } else {
            display->setTextColor(WHITE);
        }

        // Game name
        display->setCursor(10, yPos);
        display->print(gameNames[i]);

        // High score
        display->setCursor(10, yPos + 8);
        display->print("High: ");
        display->print(highScores[i]);

        // Games played
        display->setCursor(60, yPos + 8);
        display->print("Games: ");
        display->print(gamesPlayed[i]);

        display->setTextColor(WHITE);
        yPos += 24;
    }

    display->setCursor(10, 58);
    display->println("Press to return");

    update();
}

void UI::showAbout() {
    display->clearDisplay();
    display->setTextSize(1);
    drawCenteredText("ABOUT", 5);
    
    display->setCursor(5, 20);
    display->println("Kodiplay v1.0.0");
    display->setCursor(5, 32);
    display->println("Created with love by");
    display->setCursor(5, 44);
    display->println("Kodibot.id team");
    display->setCursor(5, 54);
    display->println("Enjoy the games!");
    
    update();
}

void UI::drawGrid(int x, int y, int cellSize, byte grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int px = x + j * cellSize;
            int py = y + i * cellSize;
            
            display->drawRect(px, py, cellSize, cellSize, WHITE);
            
            if (grid[i][j] == 1) {
                display->fillRect(px + 1, py + 1, cellSize - 2, cellSize - 2, WHITE);
            }
        }
    }
}

void UI::drawCenteredText(const char* text, int y, int textSize) {
    display->setTextSize(textSize);
    display->setTextColor(WHITE);
    int16_t x1, y1;
    uint16_t w, h;
    display->getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
    display->setCursor((SCREEN_WIDTH - w) / 2, y);
    display->print(text);
}

void UI::drawMenuItem(const char* text, int y, bool selected) {
    if (selected) {
        display->fillRect(5, y - 2, 118, 11, WHITE);
        display->setTextColor(BLACK);
        display->setCursor(10, y);
        display->print("> ");
    } else {
        display->setTextColor(WHITE);
        display->setCursor(10, y);
        display->print("  ");
    }
    
    display->print(text);
    display->setTextColor(WHITE);
}

void UI::showCountingPuzzle(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    CountingPuzzle& puzzle = PuzzleCount::getPuzzle(questionNum);
    
    // Header with timer
    display->setTextSize(1);
    display->setCursor(0, 0);
    display->print("Q");
    display->print(questionNum + 1);
    display->print("/");
    display->print(ctx.totalQuestions);
    
    display->setCursor(55, 0);
    display->print("T:");
    display->print(ctx.timeRemaining);
    display->print("s");
    
    display->setCursor(100, 0);
    display->print("S:");
    display->print(ctx.score);
    
    // Draw left and right dice
    int diceSize = 8;
    int startY = 14;
    
    // Left dice
    drawGrid(10, startY, diceSize, puzzle.leftGrid);
    
    // Plus sign
    display->setCursor(52, startY + 10);
    display->setTextSize(2);
    display->print("+");
    display->setTextSize(1);
    
    // Right dice
    drawGrid(70, startY, diceSize, puzzle.rightGrid);
    
    // Question
    display->setCursor(45, 42);
    display->print("Total?");
    
    // Answer options
    int answerY = 52;
    for (int i = 0; i < 4; i++) {
        int x = 10 + i * 28;
        
        if (i == ctx.selectedAnswer) {
            display->fillRect(x - 2, answerY - 2, 22, 12, WHITE);
            display->setTextColor(BLACK);
        } else {
            display->drawRect(x - 2, answerY - 2, 22, 12, WHITE);
            display->setTextColor(WHITE);
        }
        
        display->setCursor(x + 4, answerY);
        display->print(puzzle.options[i]);
        display->setTextColor(WHITE);
    }
    
    update();
}

#endif // UI_H
