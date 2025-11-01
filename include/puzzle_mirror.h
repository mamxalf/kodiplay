#ifndef PUZZLE_MIRROR_H
#define PUZZLE_MIRROR_H

#include <Arduino.h>
#include "config.h"

enum MirrorType {
    MIRROR_NONE,           // No mirroring
    MIRROR_HORIZONTAL,     // Left-right mirror
    MIRROR_VERTICAL,       // Top-bottom mirror
    MIRROR_DIAGONAL_MAIN,  // Main diagonal (top-left to bottom-right)
    MIRROR_DIAGONAL_ANTI,  // Anti-diagonal (top-right to bottom-left)
    MIRROR_ROTATE_90,      // 90 degree rotation
    MIRROR_ROTATE_180,     // 180 degree rotation
    DUPLICATE              // Exact copy
};

struct MirrorPuzzle {
    byte sourceGrid[GRID_SIZE][GRID_SIZE];
    byte targetGrid[GRID_SIZE][GRID_SIZE];
    MirrorType correctAnswer;
    MirrorType options[4];  // 4 multiple choice options
};

class PuzzleMirror {
public:
    static void generatePuzzles(int count, Difficulty difficulty);
    static MirrorPuzzle& getPuzzle(int index);
    static int getTotalPuzzles();
    static const char* getMirrorTypeName(MirrorType type);
    
private:
    static MirrorPuzzle puzzles[HARD_PUZZLES];
    static int puzzleCount;
    
    static void clearGrid(byte grid[GRID_SIZE][GRID_SIZE]);
    static void fillRandomGrid(byte grid[GRID_SIZE][GRID_SIZE], int cellCount);
    static void applyMirrorType(byte source[GRID_SIZE][GRID_SIZE], 
                                byte target[GRID_SIZE][GRID_SIZE], 
                                MirrorType type);
    static void copyGrid(byte source[GRID_SIZE][GRID_SIZE], 
                        byte dest[GRID_SIZE][GRID_SIZE]);
    static void generateUniqueOptions(MirrorPuzzle& puzzle, MirrorType correct);
};

// Static variable definitions
MirrorPuzzle PuzzleMirror::puzzles[HARD_PUZZLES];
int PuzzleMirror::puzzleCount = 0;

void PuzzleMirror::generatePuzzles(int count, Difficulty difficulty) {
    puzzleCount = count;
    
    for (int p = 0; p < count; p++) {
        // Clear grids
        clearGrid(puzzles[p].sourceGrid);
        clearGrid(puzzles[p].targetGrid);
        
        // Determine complexity based on difficulty
        int maxCells = 0;
        switch(difficulty) {
            case EASY: maxCells = 4; break;
            case MEDIUM: maxCells = 5; break;
            case HARD: maxCells = 7; break;
        }
        
        int cellCount = random(3, maxCells + 1);
        
        // Fill source grid
        fillRandomGrid(puzzles[p].sourceGrid, cellCount);
        
        // Choose random mirror type (all types for variety)
        MirrorType correctType = (MirrorType)random(MIRROR_NONE, DUPLICATE + 1);
        puzzles[p].correctAnswer = correctType;
        
        // Apply the transformation
        applyMirrorType(puzzles[p].sourceGrid, puzzles[p].targetGrid, correctType);
        
        // Generate 4 unique options including the correct answer
        generateUniqueOptions(puzzles[p], correctType);
    }
}

MirrorPuzzle& PuzzleMirror::getPuzzle(int index) {
    if (index < 0 || index >= puzzleCount) {
        index = 0;
    }
    return puzzles[index];
}

int PuzzleMirror::getTotalPuzzles() {
    return puzzleCount;
}

const char* PuzzleMirror::getMirrorTypeName(MirrorType type) {
    switch(type) {
        case MIRROR_NONE: return "No Mirror";
        case MIRROR_HORIZONTAL: return "Horizontal";
        case MIRROR_VERTICAL: return "Vertical";
        case MIRROR_DIAGONAL_MAIN: return "Diag Main";
        case MIRROR_DIAGONAL_ANTI: return "Diag Anti";
        case MIRROR_ROTATE_90: return "Rotate 90";
        case MIRROR_ROTATE_180: return "Rotate 180";
        case DUPLICATE: return "Duplicate";
        default: return "Unknown";
    }
}

void PuzzleMirror::clearGrid(byte grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void PuzzleMirror::fillRandomGrid(byte grid[GRID_SIZE][GRID_SIZE], int cellCount) {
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

void PuzzleMirror::copyGrid(byte source[GRID_SIZE][GRID_SIZE], 
                            byte dest[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            dest[i][j] = source[i][j];
        }
    }
}

void PuzzleMirror::applyMirrorType(byte source[GRID_SIZE][GRID_SIZE], 
                                   byte target[GRID_SIZE][GRID_SIZE], 
                                   MirrorType type) {
    clearGrid(target);
    
    switch(type) {
        case MIRROR_NONE:
            // Random different pattern
            fillRandomGrid(target, random(2, 6));
            break;
            
        case DUPLICATE:
            // Exact copy
            copyGrid(source, target);
            break;
            
        case MIRROR_HORIZONTAL:
            // Mirror left-right
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int j = 0; j < GRID_SIZE; j++) {
                    target[i][GRID_SIZE - 1 - j] = source[i][j];
                }
            }
            break;
            
        case MIRROR_VERTICAL:
            // Mirror top-bottom
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int j = 0; j < GRID_SIZE; j++) {
                    target[GRID_SIZE - 1 - i][j] = source[i][j];
                }
            }
            break;
            
        case MIRROR_DIAGONAL_MAIN:
            // Transpose along main diagonal
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int j = 0; j < GRID_SIZE; j++) {
                    target[j][i] = source[i][j];
                }
            }
            break;
            
        case MIRROR_DIAGONAL_ANTI:
            // Transpose along anti-diagonal
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int j = 0; j < GRID_SIZE; j++) {
                    target[GRID_SIZE - 1 - j][GRID_SIZE - 1 - i] = source[i][j];
                }
            }
            break;
            
        case MIRROR_ROTATE_90:
            // Rotate 90 degrees clockwise
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int j = 0; j < GRID_SIZE; j++) {
                    target[j][GRID_SIZE - 1 - i] = source[i][j];
                }
            }
            break;
            
        case MIRROR_ROTATE_180:
            // Rotate 180 degrees
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int j = 0; j < GRID_SIZE; j++) {
                    target[GRID_SIZE - 1 - i][GRID_SIZE - 1 - j] = source[i][j];
                }
            }
            break;
    }
}

void PuzzleMirror::generateUniqueOptions(MirrorPuzzle& puzzle, MirrorType correct) {
    // Put correct answer in a random position
    int correctPos = random(0, 4);
    puzzle.options[correctPos] = correct;
    
    // Generate 3 other unique wrong options
    MirrorType allTypes[] = {
        MIRROR_NONE, MIRROR_HORIZONTAL, MIRROR_VERTICAL,
        MIRROR_DIAGONAL_MAIN, MIRROR_DIAGONAL_ANTI,
        MIRROR_ROTATE_90, MIRROR_ROTATE_180, DUPLICATE
    };
    
    int optionIndex = 0;
    for (int i = 0; i < 8 && optionIndex < 4; i++) {
        if (allTypes[i] != correct) {
            // Find next empty slot
            for (int j = 0; j < 4; j++) {
                if (j != correctPos && optionIndex < 3) {
                    bool alreadyUsed = false;
                    for (int k = 0; k < j; k++) {
                        if (k != correctPos && puzzle.options[k] == allTypes[i]) {
                            alreadyUsed = true;
                            break;
                        }
                    }
                    
                    if (!alreadyUsed) {
                        puzzle.options[j] = allTypes[i];
                        optionIndex++;
                        break;
                    }
                }
            }
        }
    }
}

#endif // PUZZLE_MIRROR_H
