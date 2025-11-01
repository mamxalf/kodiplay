#ifndef PUZZLE_COMPLETION_H
#define PUZZLE_COMPLETION_H

#include <Arduino.h>
#include "config.h"

/**
 * Completion Puzzle Structure (Interactive Mode)
 * This puzzle type shows a grid with some dots pre-filled (locked).
 * The player needs to fill the remaining empty cells to reach the target number.
 * 
 * Example:
 * Initial Grid: 2 filled dots (locked)
 * Target: 6
 * User must fill 4 more cells by clicking on empty spaces
 * Answer grid: Shows which cells should be filled
 */

struct CompletionPuzzle {
    byte initialGrid[GRID_SIZE][GRID_SIZE];  // Starting grid: 0=empty, 1=locked filled, 2=can fill
    byte answerGrid[GRID_SIZE][GRID_SIZE];   // Correct answer: 0=empty, 1=should be filled
    int filledCount;                          // Number of pre-filled (locked) dots
    int targetNumber;                         // Target number to reach
    int missingCount;                         // How many more need to be filled
};

class PuzzleCompletion {
public:
    static void generatePuzzles(int count, Difficulty difficulty);
    static CompletionPuzzle& getPuzzle(int index);
    static CompletionPuzzle* getPuzzleArray();
    static void setPuzzleCount(int count);
    static int getPuzzleCount();
    
private:
    static CompletionPuzzle puzzles[MAX_PUZZLES];
    static int puzzleCount;
    static void generateOptions(CompletionPuzzle& puzzle, int correctAnswer);
};

// Static variables
CompletionPuzzle PuzzleCompletion::puzzles[MAX_PUZZLES];
int PuzzleCompletion::puzzleCount = 0;

void PuzzleCompletion::generatePuzzles(int count, Difficulty difficulty) {
    puzzleCount = min(count, MAX_PUZZLES);
    
    for (int p = 0; p < puzzleCount; p++) {
        CompletionPuzzle& puzzle = puzzles[p];
        
        // Clear grids
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                puzzle.initialGrid[i][j] = 0;
                puzzle.answerGrid[i][j] = 0;
            }
        }
        
        // Determine range based on difficulty
        int minFilled, maxFilled, minTarget, maxTarget;
        
        switch(difficulty) {
            case EASY:
                minFilled = 2;
                maxFilled = 4;
                minTarget = 5;
                maxTarget = 8;
                break;
            case MEDIUM:
                minFilled = 3;
                maxFilled = 6;
                minTarget = 7;
                maxTarget = 11;
                break;
            case HARD:
                minFilled = 4;
                maxFilled = 7;
                minTarget = 9;
                maxTarget = 13;
                break;
            default:
                minFilled = 2;
                maxFilled = 4;
                minTarget = 5;
                maxTarget = 8;
        }
        
        // Generate filled count and target
        puzzle.filledCount = random(minFilled, maxFilled + 1);
        puzzle.targetNumber = random(max(puzzle.filledCount + 1, minTarget), maxTarget + 1);
        puzzle.missingCount = puzzle.targetNumber - puzzle.filledCount;
        
        // Ensure missing count doesn't exceed available cells (9 - filled)
        int maxMissing = 9 - puzzle.filledCount;
        if (puzzle.missingCount > maxMissing) {
            puzzle.missingCount = maxMissing;
            puzzle.targetNumber = puzzle.filledCount + puzzle.missingCount;
        }
        
        // Place pre-filled locked dots (value 1) randomly in initialGrid
        int placed = 0;
        while (placed < puzzle.filledCount) {
            int row = random(0, GRID_SIZE);
            int col = random(0, GRID_SIZE);
            if (puzzle.initialGrid[row][col] == 0) {
                puzzle.initialGrid[row][col] = 1;  // Locked filled
                placed++;
            }
        }
        
        // Create answer grid: Place additional dots for correct answer
        // First copy the locked dots
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (puzzle.initialGrid[i][j] == 1) {
                    puzzle.answerGrid[i][j] = 1;
                }
            }
        }
        
        // Add missing dots to reach target
        placed = 0;
        while (placed < puzzle.missingCount) {
            int row = random(0, GRID_SIZE);
            int col = random(0, GRID_SIZE);
            if (puzzle.answerGrid[row][col] == 0) {
                puzzle.answerGrid[row][col] = 1;
                placed++;
            }
        }
    }
    
    Serial.printf("Generated %d interactive completion puzzles\n", puzzleCount);
}

void PuzzleCompletion::generateOptions(CompletionPuzzle& puzzle, int correctAnswer) {
    // No longer needed for interactive mode
    // Kept for compatibility with loader
}

CompletionPuzzle& PuzzleCompletion::getPuzzle(int index) {
    return puzzles[index];
}

CompletionPuzzle* PuzzleCompletion::getPuzzleArray() {
    return puzzles;
}

void PuzzleCompletion::setPuzzleCount(int count) {
    puzzleCount = count;
}

int PuzzleCompletion::getPuzzleCount() {
    return puzzleCount;
}

#endif // PUZZLE_COMPLETION_H

