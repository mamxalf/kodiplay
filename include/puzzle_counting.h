#ifndef PUZZLE_COUNTING_H
#define PUZZLE_COUNTING_H

#include <Arduino.h>
#include "config.h"
#include "game_state.h"

// Dice patterns (represent standard dice faces 1-6)
const byte DICE_PATTERNS[7][3][3] = {
    // 0 - Empty
    {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    },
    // 1
    {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    },
    // 2
    {
        {1, 0, 0},
        {0, 0, 0},
        {0, 0, 1}
    },
    // 3
    {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    },
    // 4
    {
        {1, 0, 1},
        {0, 0, 0},
        {1, 0, 1}
    },
    // 5
    {
        {1, 0, 1},
        {0, 1, 0},
        {1, 0, 1}
    },
    // 6
    {
        {1, 0, 1},
        {1, 0, 1},
        {1, 0, 1}
    }
};

struct CountingPuzzle {
    byte leftGrid[3][3];   // Left dice
    byte rightGrid[3][3];  // Right dice
    int totalDots;         // Correct answer (total dots)
    int options[4];        // 4 answer options
};

class PuzzleCount {
public:
    static void generatePuzzles(int count, Difficulty difficulty);
    static CountingPuzzle& getPuzzle(int index);
    static int getTotalPuzzles();
    
private:
    static CountingPuzzle puzzles[HARD_PUZZLES];
    static int puzzleCount;
    
    static void clearGrid(byte grid[3][3]);
    static void copyDicePattern(byte dest[3][3], int diceValue);
    static int countDots(byte grid[3][3]);
    static void generateUniqueOptions(CountingPuzzle& puzzle, int correctAnswer);
};

// Static variable definitions
CountingPuzzle PuzzleCount::puzzles[HARD_PUZZLES];
int PuzzleCount::puzzleCount = 0;

void PuzzleCount::generatePuzzles(int count, Difficulty difficulty) {
    puzzleCount = count;
    
    for (int p = 0; p < count; p++) {
        int maxDice = 6;
        int minDice = 1;
        
        // Adjust difficulty
        switch(difficulty) {
            case EASY:
                maxDice = 4;  // Dice 1-4 only
                break;
            case MEDIUM:
                maxDice = 5;  // Dice 1-5
                break;
            case HARD:
                maxDice = 6;  // All dice 1-6
                break;
        }
        
        // Generate random dice values
        int leftDice = random(minDice, maxDice + 1);
        int rightDice = random(minDice, maxDice + 1);
        
        // Copy dice patterns
        copyDicePattern(puzzles[p].leftGrid, leftDice);
        copyDicePattern(puzzles[p].rightGrid, rightDice);
        
        // Calculate total
        int total = countDots(puzzles[p].leftGrid) + countDots(puzzles[p].rightGrid);
        puzzles[p].totalDots = total;
        
        // Generate 4 unique answer options
        generateUniqueOptions(puzzles[p], total);
    }
}

CountingPuzzle& PuzzleCount::getPuzzle(int index) {
    if (index < 0 || index >= puzzleCount) {
        index = 0;
    }
    return puzzles[index];
}

int PuzzleCount::getTotalPuzzles() {
    return puzzleCount;
}

void PuzzleCount::clearGrid(byte grid[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grid[i][j] = 0;
        }
    }
}

void PuzzleCount::copyDicePattern(byte dest[3][3], int diceValue) {
    if (diceValue < 0 || diceValue > 6) {
        diceValue = 1;
    }
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            dest[i][j] = DICE_PATTERNS[diceValue][i][j];
        }
    }
}

int PuzzleCount::countDots(byte grid[3][3]) {
    int count = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            count += grid[i][j];
        }
    }
    return count;
}

void PuzzleCount::generateUniqueOptions(CountingPuzzle& puzzle, int correctAnswer) {
    // Put correct answer in random position
    int correctPos = random(0, 4);
    puzzle.options[correctPos] = correctAnswer;
    
    // Generate 3 other unique wrong options
    bool used[13] = {false}; // Max total = 12 (6+6)
    used[correctAnswer] = true;
    
    int optionsAdded = 0;
    for (int i = 0; i < 4 && optionsAdded < 3; i++) {
        if (i == correctPos) continue;
        
        // Generate wrong answer close to correct answer
        int wrongAnswer;
        int attempts = 0;
        do {
            int offset = random(-2, 3); // -2, -1, 0, 1, 2
            wrongAnswer = correctAnswer + offset;
            
            // Keep in valid range
            if (wrongAnswer < 2) wrongAnswer = 2;
            if (wrongAnswer > 12) wrongAnswer = 12;
            
            attempts++;
        } while (used[wrongAnswer] && attempts < 20);
        
        if (!used[wrongAnswer]) {
            puzzle.options[i] = wrongAnswer;
            used[wrongAnswer] = true;
            optionsAdded++;
        }
    }
    
    // Fill remaining slots if needed
    for (int i = 0; i < 4; i++) {
        if (i != correctPos && puzzle.options[i] == 0) {
            for (int val = 2; val <= 12; val++) {
                if (!used[val]) {
                    puzzle.options[i] = val;
                    used[val] = true;
                    break;
                }
            }
        }
    }
}

#endif // PUZZLE_COUNTING_H