#ifndef UI_H
#define UI_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"
#include "game_state.h"
#include "puzzle_logic.h"
#include "puzzle_mirror.h"
#include "puzzle_counting.h"
#include "puzzle_completion.h"
#include "puzzle_coordinate.h"

class UI {
public:
    static void init();
    static void update();
    static Adafruit_SSD1306* getDisplay() { return display; }
    
    // Screen rendering
    static void showMenu();
    static void showGameSelect();
    static void showDifficultySelect();
    static void showLogicPuzzleInteractive(int questionNum);
    static void showMirrorPuzzleInteractive(int questionNum);
    static void showCountingPuzzle(int questionNum);
    static void showCompletionPuzzleInteractive(int questionNum);
    static void showCoordinatePuzzle(int questionNum);
    static void showFeedback(bool correct, int correctAnswer);
    static void showGameOver(int score, int total, int highScore);
    static void showStats();
    static void showAbout();
    
    // Helper functions
    static void drawGrid(int x, int y, int cellSize, byte grid[GRID_SIZE][GRID_SIZE]);
    static void drawCompletionGrid(int x, int y, int cellSize, byte initialGrid[GRID_SIZE][GRID_SIZE], 
                                   byte userGrid[GRID_SIZE][GRID_SIZE], int cursorRow, int cursorCol, bool editing);
    static void drawAnswerGrid(int x, int y, int cellSize, byte grid[GRID_SIZE][GRID_SIZE], 
                               int cursorRow, int cursorCol, bool editing);
    static void drawShape(int x, int y, int size, ShapeType shape);
    static void drawCoordinateGrid(int x, int y, int cellW, int cellH, CoordinatePuzzle& puzzle);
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
    const char* gameTypes[] = {"Logic Puzzle", "Mirror Puzzle", "Count Puzzle", "Complete Puzzle", "Coordinate Puzzle"};
    
    for (int i = 0; i < 5; i++) {
        drawMenuItem(gameTypes[i], 18 + i * 10, i == ctx.selectedMenuItem);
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

void UI::drawAnswerGrid(int x, int y, int cellSize, byte grid[GRID_SIZE][GRID_SIZE], 
                       int cursorRow, int cursorCol, bool editing) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int px = x + j * cellSize;
            int py = y + i * cellSize;
            
            // Draw cell border
            display->drawRect(px, py, cellSize, cellSize, WHITE);
            
            // Fill if set
            if (grid[i][j] == 1) {
                display->fillRect(px + 1, py + 1, cellSize - 2, cellSize - 2, WHITE);
            }
            
            // Draw cursor if this is current position
            if (editing && i == cursorRow && j == cursorCol) {
                // Blinking cursor effect
                if ((millis() / 300) % 2 == 0) {
                    // Draw thick border for cursor
                    for (int b = 0; b < 2; b++) {
                        display->drawRect(px - 1 - b, py - 1 - b, cellSize + 2 + b*2, cellSize + 2 + b*2, WHITE);
                    }
                }
            }
        }
    }
}

void UI::showLogicPuzzleInteractive(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    LogicPuzzle& puzzle = PuzzleLogic::getPuzzle(questionNum);
    
    // Header
    display->setTextSize(1);
    display->setCursor(0, 0);
    display->print("Q");
    display->print(questionNum + 1);
    display->print("/");
    display->print(ctx.totalQuestions);
    
    display->setCursor(50, 0);
    display->print("T:");
    display->print(ctx.timeRemaining);
    display->print("s");
    
    display->setCursor(100, 0);
    display->print("S:");
    display->print(ctx.score);
    
    // Draw grids
    int cellSize = 7;
    int startY = 12;
    
    // Grid 1
    drawGrid(5, startY, cellSize, puzzle.grid1);
    
    // Operation
    display->setTextSize(1);
    display->setCursor(28, startY + 8);
    display->print(puzzle.operation);
    
    // Grid 2
    drawGrid(38, startY, cellSize, puzzle.grid2);
    
    // Equals
    display->setCursor(66, startY + 8);
    display->print("=");
    
    // Answer grid (user fills this)
    extern byte userAnswerGrid[3][3];
    extern int cursorRow, cursorCol;
    extern bool editMode;
    
    drawAnswerGrid(75, startY, cellSize, userAnswerGrid, cursorRow, cursorCol, editMode);
    
    // Instructions
    display->setCursor(0, 38);
    display->setTextSize(1);
    display->print("Move:Joy Fill:Tap");
    display->setCursor(0, 48);
    display->print("Submit:Hold 2s");
    
    // Progress bar if holding button
    extern unsigned long buttonPressStart;
    if (buttonPressStart > 0) {
        unsigned long holdTime = millis() - buttonPressStart;
        int progress = map(holdTime, 0, 2000, 0, 128);
        progress = constrain(progress, 0, 128);
        
        display->drawRect(0, 58, 128, 6, WHITE);
        display->fillRect(1, 59, progress - 2, 4, WHITE);
    }
    
    update();
}

void UI::showMirrorPuzzleInteractive(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    MirrorPuzzle& puzzle = PuzzleMirror::getPuzzle(questionNum);
    
    // Header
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
    
    // Draw source and answer grids
    int gridSize = 9;
    int startY = 14;
    
    // Source grid (left)
    display->setCursor(5, startY);
    display->print("Source:");
    drawGrid(10, startY + 10, gridSize, puzzle.sourceGrid);
    
    // Arrow
    display->setCursor(50, startY + 18);
    display->print("->");
    
    // Answer grid (user draws this)
    display->setCursor(70, startY);
    display->print("Draw:");
    
    extern byte userAnswerGrid[3][3];
    extern int cursorRow, cursorCol;
    extern bool editMode;
    
    drawAnswerGrid(75, startY + 10, gridSize, userAnswerGrid, cursorRow, cursorCol, editMode);
    
    // Instructions
    display->setCursor(0, 48);
    display->setTextSize(1);
    display->print("Move&Fill Hold=OK");
    
    // Progress bar if holding button
    extern unsigned long buttonPressStart;
    if (buttonPressStart > 0) {
        unsigned long holdTime = millis() - buttonPressStart;
        int progress = map(holdTime, 0, 2000, 0, 128);
        progress = constrain(progress, 0, 128);
        
        display->drawRect(0, 58, 128, 6, WHITE);
        display->fillRect(1, 59, progress - 2, 4, WHITE);
    }
    
    update();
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

void UI::drawCompletionGrid(int x, int y, int cellSize, byte initialGrid[GRID_SIZE][GRID_SIZE], 
                            byte userGrid[GRID_SIZE][GRID_SIZE], int cursorRow, int cursorCol, bool editing) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int px = x + j * cellSize;
            int py = y + i * cellSize;
            
            // Draw cell border
            display->drawRect(px, py, cellSize, cellSize, WHITE);
            
            // Check if this is a locked (pre-filled) cell
            bool isLocked = (initialGrid[i][j] == 1);
            bool userFilled = (userGrid[i][j] == 1);
            
            if (isLocked) {
                // Locked cells: solid fill with X pattern to show they're locked
                display->fillRect(px + 1, py + 1, cellSize - 2, cellSize - 2, WHITE);
                // Optional: draw X to indicate locked
                display->drawLine(px + 1, py + 1, px + cellSize - 2, py + cellSize - 2, BLACK);
                display->drawLine(px + cellSize - 2, py + 1, px + 1, py + cellSize - 2, BLACK);
            } else if (userFilled) {
                // User-filled cells: solid fill (editable)
                display->fillRect(px + 1, py + 1, cellSize - 2, cellSize - 2, WHITE);
            }
            
            // Draw cursor if this is current position (only on non-locked cells)
            if (editing && i == cursorRow && j == cursorCol && !isLocked) {
                // Blinking cursor effect
                if ((millis() / 300) % 2 == 0) {
                    // Draw thick border for cursor
                    for (int b = 0; b < 2; b++) {
                        display->drawRect(px - 1 - b, py - 1 - b, cellSize + 2 + b*2, cellSize + 2 + b*2, WHITE);
                    }
                }
            }
        }
    }
}

void UI::showCompletionPuzzleInteractive(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    CompletionPuzzle& puzzle = PuzzleCompletion::getPuzzle(questionNum);
    
    // Header
    display->setTextSize(1);
    display->setCursor(0, 0);
    display->print("Q");
    display->print(questionNum + 1);
    display->print("/");
    display->print(ctx.totalQuestions);
    
    display->setCursor(50, 0);
    display->print("T:");
    display->print(ctx.timeRemaining);
    display->print("s");
    
    display->setCursor(100, 0);
    display->print("S:");
    display->print(ctx.score);
    
    // Show target
    display->setCursor(0, 10);
    display->print("Target: ");
    display->print(puzzle.targetNumber);
    
    // Draw interactive grid
    extern byte userAnswerGrid[3][3];
    extern int cursorRow, cursorCol;
    extern bool editMode;
    
    int cellSize = 9;
    int startY = 22;
    int gridX = (SCREEN_WIDTH - (cellSize * 3)) / 2;
    
    drawCompletionGrid(gridX, startY, cellSize, puzzle.initialGrid, userAnswerGrid, 
                      cursorRow, cursorCol, editMode);
    
    // Instructions
    display->setCursor(0, 52);
    display->setTextSize(1);
    display->print("X=locked Fill:Tap");
    display->setCursor(0, 60);
    display->print("Submit:Hold 2s");
    
    // Progress bar if holding button
    extern unsigned long buttonPressStart;
    if (buttonPressStart > 0) {
        unsigned long holdTime = millis() - buttonPressStart;
        int progress = map(holdTime, 0, 2000, 0, 128);
        progress = constrain(progress, 0, 128);
        
        display->drawRect(0, 58, 128, 6, WHITE);
        display->fillRect(1, 59, progress - 2, 4, WHITE);
    }
    
    update();
}

void UI::drawShape(int x, int y, int size, ShapeType shape) {
    switch(shape) {
        case SHAPE_CIRCLE:
            display->fillCircle(x, y, size/2, WHITE);
            break;
        case SHAPE_SQUARE:
            display->fillRect(x - size/2, y - size/2, size, size, WHITE);
            break;
        case SHAPE_TRIANGLE:
            // Draw filled triangle
            display->fillTriangle(x, y - size/2, x - size/2, y + size/2, x + size/2, y + size/2, WHITE);
            break;
        case SHAPE_STAR:
            // Draw a simple star (4-pointed)
            display->drawLine(x, y - size/2, x, y + size/2, WHITE);
            display->drawLine(x - size/2, y, x + size/2, y, WHITE);
            display->drawLine(x - size/3, y - size/3, x + size/3, y + size/3, WHITE);
            display->drawLine(x - size/3, y + size/3, x + size/3, y - size/3, WHITE);
            break;
    }
}

void UI::drawCoordinateGrid(int x, int y, int cellW, int cellH, CoordinatePuzzle& puzzle) {
    // Draw grid (6x6 coordinate system)
    // X-axis: 1-6, Y-axis: A-F (0-5)
    
    // Draw vertical lines (columns)
    for (int col = 0; col <= 6; col++) {
        display->drawLine(x + col * cellW, y, x + col * cellW, y + 6 * cellH, WHITE);
    }
    
    // Draw horizontal lines (rows)
    for (int row = 0; row <= 6; row++) {
        display->drawLine(x, y + row * cellH, x + 6 * cellW, y + row * cellH, WHITE);
    }
    
    // Draw X-axis labels (1-6)
    display->setTextSize(1);
    for (int i = 0; i < 6; i++) {
        display->setCursor(x + i * cellW + cellW/2 - 2, y + 6 * cellH + 2);
        display->print(i + 1);
    }
    
    // Draw Y-axis labels (A-F)
    const char yLabels[] = {'A', 'B', 'C', 'D', 'E', 'F'};
    for (int i = 0; i < 6; i++) {
        display->setCursor(x - 8, y + i * cellH + cellH/2 - 3);
        display->print(yLabels[i]);
    }
    
    // Draw shapes on grid
    for (int i = 0; i < 4; i++) {
        if (puzzle.shapes[i] >= 0) {  // Valid shape
            int gridX = puzzle.shapePosX[i] - 1;  // Convert from 1-6 to 0-5
            int gridY = puzzle.shapePosY[i];       // Already 0-5
            
            int centerX = x + gridX * cellW + cellW/2;
            int centerY = y + gridY * cellH + cellH/2;
            
            drawShape(centerX, centerY, min(cellW, cellH) - 2, puzzle.shapes[i]);
        }
    }
}

void UI::showCoordinatePuzzle(int questionNum) {
    display->clearDisplay();
    
    GameContext& ctx = GameStateManager::getContext();
    CoordinatePuzzle& puzzle = PuzzleCoordinate::getPuzzle(questionNum);
    
    // Header
    display->setTextSize(1);
    display->setCursor(0, 0);
    display->print("Q");
    display->print(questionNum + 1);
    display->print("/");
    display->print(ctx.totalQuestions);
    
    display->setCursor(50, 0);
    display->print("T:");
    display->print(ctx.timeRemaining);
    display->print("s");
    
    display->setCursor(100, 0);
    display->print("S:");
    display->print(ctx.score);
    
    // Show which shape to find
    display->setCursor(0, 10);
    display->print("Find: ");
    const char* shapeNames[] = {"Circle", "Square", "Triangle", "Star"};
    if (puzzle.targetShapeIndex < 4 && puzzle.shapes[puzzle.targetShapeIndex] >= 0) {
        display->print(shapeNames[puzzle.shapes[puzzle.targetShapeIndex]]);
    }
    
    // Draw coordinate grid (smaller to fit on screen)
    int cellW = 8;
    int cellH = 5;
    int gridX = 15;
    int gridY = 20;
    
    drawCoordinateGrid(gridX, gridY, cellW, cellH, puzzle);
    
    // Show answer options
    display->setCursor(90, 20);
    display->print("A:");
    char yLabel = 'A' + puzzle.options[0].y;
    display->print(puzzle.options[0].x);
    display->print(yLabel);
    
    display->setCursor(90, 28);
    display->print("B:");
    yLabel = 'A' + puzzle.options[1].y;
    display->print(puzzle.options[1].x);
    display->print(yLabel);
    
    display->setCursor(90, 36);
    display->print("C:");
    yLabel = 'A' + puzzle.options[2].y;
    display->print(puzzle.options[2].x);
    display->print(yLabel);
    
    display->setCursor(90, 44);
    display->print("D:");
    yLabel = 'A' + puzzle.options[3].y;
    display->print(puzzle.options[3].x);
    display->print(yLabel);
    
    // Highlight selected answer
    int selectedY = 20 + ctx.selectedAnswer * 8;
    display->drawRect(88, selectedY - 2, 38, 10, WHITE);
    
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
        if (ctx.gameType == GAME_COUNTING || ctx.gameType == GAME_COMPLETION || ctx.gameType == GAME_COORDINATE) {
            display->setCursor(25, 35);
            display->print("Answer: ");
            display->print(correctAnswer);
        } else {
            display->setCursor(20, 35);
            display->print("See correct grid");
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
    const char* gameNames[] = {"Logic", "Mirror", "Count", "Complete", "Coordinate"};

    // Show current game type name
    display->setCursor(10, 18);
    display->print("View: ");
    display->print(gameNames[ctx.selectedMenuItem]);

    // Show navigation arrows
    display->setCursor(0, 30);
    if (ctx.selectedMenuItem > 0) display->print("<");
    display->setCursor(120, 30);
    if (ctx.selectedMenuItem < 4) display->print(">");

    // Show detailed statistics for current game
    int highScore = 0;
    int gamesPlayed = 0;

    if (ctx.selectedMenuItem == 0) { // Logic
        highScore = Storage::getHighScoreLogic();
        gamesPlayed = Storage::getTotalGamesLogic();
    } else if (ctx.selectedMenuItem == 1) { // Mirror
        highScore = Storage::getHighScoreMirror();
        gamesPlayed = Storage::getTotalGamesMirror();
    } else if (ctx.selectedMenuItem == 2) { // Counting
        highScore = Storage::getHighScoreCounting();
        gamesPlayed = Storage::getTotalGamesCounting();
    } else if (ctx.selectedMenuItem == 3) { // Completion
        highScore = Storage::getHighScoreCompletion();
        gamesPlayed = Storage::getTotalGamesCompletion();
    } else { // Coordinate
        highScore = Storage::getHighScoreCoordinate();
        gamesPlayed = Storage::getTotalGamesCoordinate();
    }

    display->setCursor(10, 35);
    display->print("High Score: ");
    display->print(highScore);

    display->setCursor(10, 45);
    display->print("Games Played: ");
    display->print(gamesPlayed);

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

#endif // UI_H