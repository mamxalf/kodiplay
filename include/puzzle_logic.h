#ifndef PUZZLE_LOGIC_H
#define PUZZLE_LOGIC_H

#include <Arduino.h>
#include "config.h"

struct LogicPuzzle {
    byte grid1[GRID_SIZE][GRID_SIZE];
    byte grid2[GRID_SIZE][GRID_SIZE];
    byte result[GRID_SIZE][GRID_SIZE];
    char operation; // '+' or '-'
    int answer;
};

class PuzzleLogic {
public:
    static void generatePuzzles(int count, Difficulty difficulty);
    static LogicPuzzle& getPuzzle(int index);
    static int getTotalPuzzles();
    static void setPuzzleCount(int count) { puzzleCount = count; }
    static LogicPuzzle* getPuzzleArray() { return puzzles; }
    
private:
    static LogicPuzzle puzzles[HARD_PUZZLES];
    static int puzzleCount;
    
    static void clearGrid(byte grid[GRID_SIZE][GRID_SIZE]);
    static void fillRandomGrid(byte grid[GRID_SIZE][GRID_SIZE], int cellCount);
    static int countFilledCells(byte grid[GRID_SIZE][GRID_SIZE]);
    static void calculateResult(LogicPuzzle& puzzle);
};

// Static variable definitions
LogicPuzzle PuzzleLogic::puzzles[HARD_PUZZLES];
int PuzzleLogic::puzzleCount = 0;

void PuzzleLogic::generatePuzzles(int count, Difficulty difficulty) {
    puzzleCount = count;
    
    for (int p = 0; p < count; p++) {
        // Clear all grids
        clearGrid(puzzles[p].grid1);
        clearGrid(puzzles[p].grid2);
        clearGrid(puzzles[p].result);
        
        // Random operation
        puzzles[p].operation = random(0, 2) == 0 ? '+' : '-';
        
        // Determine max cells based on difficulty
        int maxCells = 0;
        switch(difficulty) {
            case EASY: maxCells = 4; break;
            case MEDIUM: maxCells = 5; break;
            case HARD: maxCells = 6; break;
        }
        
        // Random cell counts
        int cells1 = random(2, maxCells + 1);
        int cells2 = random(2, maxCells + 1);
        
        // Fill grids
        fillRandomGrid(puzzles[p].grid1, cells1);
        fillRandomGrid(puzzles[p].grid2, cells2);
        
        // Calculate result
        calculateResult(puzzles[p]);
    }
}

LogicPuzzle& PuzzleLogic::getPuzzle(int index) {
    if (index < 0 || index >= puzzleCount) {
        index = 0;
    }
    return puzzles[index];
}

int PuzzleLogic::getTotalPuzzles() {
    return puzzleCount;
}

void PuzzleLogic::clearGrid(byte grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void PuzzleLogic::fillRandomGrid(byte grid[GRID_SIZE][GRID_SIZE], int cellCount) {
    int filled = 0;
    int attempts = 0;
    const int maxAttempts = 50;
    
    while (filled < cellCount && attempts < maxAttempts) {
        int r = random(0, GRID_SIZE);
        int c = random(0, GRID_SIZE);
        
        if (grid[r][c] == 0) {
            grid[r][c] = 1;
            filled++;
        }
        attempts++;
    }
}

int PuzzleLogic::countFilledCells(byte grid[GRID_SIZE][GRID_SIZE]) {
    int count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            count += grid[i][j];
        }
    }
    return count;
}

void PuzzleLogic::calculateResult(LogicPuzzle& puzzle) {
    int answer = 0;
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (puzzle.operation == '+') {
                puzzle.result[i][j] = puzzle.grid1[i][j] | puzzle.grid2[i][j];
            } else { // subtraction
                puzzle.result[i][j] = puzzle.grid1[i][j] && !puzzle.grid2[i][j];
            }
            answer += puzzle.result[i][j];
        }
    }
    
    puzzle.answer = answer;
}

#endif // PUZZLE_LOGIC_H
