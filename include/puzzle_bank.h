#ifndef PUZZLE_BANK_H
#define PUZZLE_BANK_H

#include <Arduino.h>
#include "config.h"
#include "puzzle_logic.h"
#include "puzzle_mirror.h"
#include "puzzle_counting.h"
#include "puzzle_coordinate.h"

// Offline puzzle bank (fallback when online fails)
namespace PuzzleBank {

// ============ LOGIC PUZZLES - EASY ============
const LogicPuzzle LOGIC_EASY[] PROGMEM = {
    {{{1,1,0},{0,0,0},{0,0,1}}, {{0,1,0},{1,0,1},{0,0,0}}, {{1,1,0},{1,0,1},{0,0,1}}, '+', 5},
    {{{1,0,0},{1,0,0},{1,0,0}}, {{0,0,0},{0,1,0},{0,0,0}}, {{1,0,0},{1,1,0},{1,0,0}}, '+', 4},
    {{{0,1,0},{0,1,0},{0,1,0}}, {{1,0,0},{0,0,0},{0,0,1}}, {{1,1,0},{0,1,0},{0,1,1}}, '+', 5},
    {{{1,0,1},{0,0,0},{1,0,1}}, {{0,1,0},{1,0,1},{0,1,0}}, {{1,1,1},{1,0,1},{1,1,1}}, '+', 8},
    {{{1,1,1},{0,0,0},{0,0,0}}, {{1,0,0},{1,0,0},{1,0,0}}, {{0,1,1},{1,0,0},{1,0,0}}, '-', 5},
    {{{0,0,1},{0,1,0},{1,0,0}}, {{1,0,0},{0,0,0},{0,0,1}}, {{1,0,1},{0,1,0},{1,0,1}}, '+', 5},
    {{{1,1,0},{1,1,0},{0,0,0}}, {{0,0,1},{0,0,1},{0,0,0}}, {{1,1,1},{1,1,1},{0,0,0}}, '+', 6},
    {{{1,0,1},{0,1,0},{1,0,1}}, {{0,1,0},{1,0,1},{0,1,0}}, {{1,1,1},{1,1,1},{1,1,1}}, '+', 9},
};

const LogicPuzzle LOGIC_MEDIUM[] PROGMEM = {
    {{{1,1,0},{0,1,1},{1,0,1}}, {{1,0,0},{0,1,0},{0,0,1}}, {{0,1,0},{0,0,1},{1,0,0}}, '-', 3},
    {{{1,0,1},{1,0,1},{1,0,1}}, {{0,1,0},{0,1,0},{0,1,0}}, {{1,1,1},{1,1,1},{1,1,1}}, '+', 9},
    {{{1,1,1},{1,0,0},{0,0,0}}, {{0,0,1},{0,1,0},{1,0,0}}, {{1,1,0},{1,1,0},{1,0,0}}, '+', 6},
    {{{0,1,1},{1,0,1},{1,1,0}}, {{1,0,0},{0,1,0},{0,0,1}}, {{1,1,1},{1,1,1},{1,1,1}}, '+', 9},
    {{{1,0,1},{0,1,0},{1,0,1}}, {{0,1,0},{1,0,1},{0,1,0}}, {{1,1,1},{1,1,1},{1,1,1}}, '+', 9},
    {{{1,1,1},{0,1,1},{0,0,1}}, {{0,0,1},{1,0,0},{1,1,0}}, {{1,1,0},{1,1,1},{1,1,1}}, '+', 8},
    {{{1,0,1},{1,1,0},{0,1,1}}, {{0,1,0},{0,1,1},{1,0,0}}, {{1,1,1},{1,0,1},{1,1,1}}, '+', 8},
};

const LogicPuzzle LOGIC_HARD[] PROGMEM = {
    {{{1,1,1},{0,1,1},{0,0,0}}, {{0,0,0},{1,1,0},{0,0,0}}, {{1,1,1},{1,0,1},{0,0,0}}, '+', 7},
    {{{1,0,1},{1,1,1},{1,0,1}}, {{0,1,0},{1,0,1},{0,1,0}}, {{1,1,1},{0,1,0},{1,1,1}}, '-', 7},
    {{{1,1,1},{1,0,1},{1,1,1}}, {{0,1,0},{0,1,0},{0,1,0}}, {{1,0,1},{1,1,1},{1,0,1}}, '-', 7},
    {{{1,0,1},{0,1,0},{1,0,1}}, {{1,1,1},{1,1,1},{1,1,1}}, {{0,1,0},{1,0,1},{0,1,0}}, '-', 4},
    {{{1,1,1},{1,1,1},{1,1,1}}, {{1,0,1},{0,1,0},{1,0,1}}, {{0,1,0},{1,0,1},{0,1,0}}, '-', 4},
    {{{1,0,1},{1,1,1},{0,1,0}}, {{0,1,0},{1,0,1},{1,0,1}}, {{1,1,1},{0,1,0},{1,1,1}}, '+', 8},
    {{{1,1,0},{0,1,1},{1,0,1}}, {{1,0,1},{1,0,0},{0,1,1}}, {{0,1,1},{1,1,1},{1,1,0}}, '+', 8},
    {{{1,1,1},{0,0,0},{1,1,1}}, {{0,1,0},{1,1,1},{0,1,0}}, {{1,0,1},{1,1,1},{1,0,1}}, '+', 8},
    {{{0,1,0},{1,1,1},{0,1,0}}, {{1,0,1},{0,1,0},{1,0,1}}, {{1,1,1},{1,0,1},{1,1,1}}, '+', 8},
    {{{1,1,1},{1,0,1},{1,1,1}}, {{1,0,1},{0,1,0},{1,0,1}}, {{0,1,0},{1,1,1},{0,1,0}}, '-', 5},
};

const int LOGIC_EASY_COUNT = sizeof(LOGIC_EASY) / sizeof(LogicPuzzle);
const int LOGIC_MEDIUM_COUNT = sizeof(LOGIC_MEDIUM) / sizeof(LogicPuzzle);
const int LOGIC_HARD_COUNT = sizeof(LOGIC_HARD) / sizeof(LogicPuzzle);

// ============ COMPLETION PUZZLES - EASY ============
// initialGrid, answerGrid, filledCount, targetNumber, missingCount
const CompletionPuzzle COMPLETION_EASY[] PROGMEM = {
    {{{1,0,0},{0,0,0},{0,0,1}}, {{1,0,2},{0,0,0},{0,0,1}}, 2, 4, 1},
    {{{1,0,0},{1,0,0},{0,0,0}}, {{1,2,0},{1,0,0},{0,0,2}}, 2, 5, 2},
    {{{1,0,0},{1,0,0},{1,0,0}}, {{1,0,0},{1,2,0},{1,0,0}}, 3, 5, 1},
    {{{0,1,0},{0,1,0},{0,0,0}}, {{2,1,2},{0,1,0},{0,0,0}}, 2, 4, 2},
    {{{1,0,1},{0,0,0},{1,0,1}}, {{1,0,1},{0,2,0},{1,2,1}}, 4, 8, 2},
    {{{1,1,0},{1,0,0},{0,0,0}}, {{1,1,2},{1,2,2},{0,0,0}}, 3, 6, 3},
    {{{0,0,0},{1,1,1},{0,0,0}}, {{0,0,0},{1,1,1},{0,2,0}}, 3, 5, 1},
    {{{1,0,1},{0,1,0},{1,0,1}}, {{1,2,1},{2,1,2},{1,2,1}}, 4, 8, 4},
};

const CompletionPuzzle COMPLETION_MEDIUM[] PROGMEM = {
    {{{1,0,1},{0,1,0},{1,0,1}}, {{1,2,1},{2,1,2},{1,2,1}}, 4, 9, 4},
    {{{1,1,1},{0,0,0},{0,0,0}}, {{1,1,1},{2,0,2},{0,0,0}}, 3, 7, 2},
    {{{1,0,0},{1,1,0},{1,0,0}}, {{1,2,0},{1,1,2},{1,2,0}}, 4, 7, 3},
    {{{0,1,1},{1,0,1},{1,1,0}}, {{2,1,1},{1,2,1},{1,1,2}}, 6, 8, 3},
    {{{1,1,0},{1,0,0},{0,0,0}}, {{1,1,2},{1,2,2},{0,0,0}}, 3, 6, 3},
    {{{1,0,1},{1,1,1},{1,0,1}}, {{1,2,1},{1,1,1},{1,2,1}}, 6, 9, 2},
    {{{0,1,1},{0,1,0},{1,0,0}}, {{2,1,1},{2,1,2},{1,2,0}}, 4, 7, 4},
};

const CompletionPuzzle COMPLETION_HARD[] PROGMEM = {
    {{{1,1,1},{1,0,1},{1,1,1}}, {{1,1,1},{1,2,1},{1,1,1}}, 8, 12, 1},
    {{{1,0,1},{1,1,1},{1,0,1}}, {{1,2,1},{1,1,1},{1,2,1}}, 6, 10, 2},
    {{{1,1,0},{1,0,1},{0,1,1}}, {{1,1,2},{1,2,1},{2,1,1}}, 6, 10, 3},
    {{{0,1,1},{1,1,1},{1,1,0}}, {{2,1,1},{1,1,1},{1,1,2}}, 7, 10, 2},
    {{{1,0,1},{0,1,0},{1,1,1}}, {{1,2,1},{2,1,2},{1,1,1}}, 6, 11, 4},
    {{{1,1,1},{0,0,1},{1,0,0}}, {{1,1,1},{2,2,1},{1,2,2}}, 5, 10, 4},
    {{{0,1,1},{1,1,0},{1,0,1}}, {{2,1,1},{1,1,2},{1,2,1}}, 6, 11, 3},
};

const int COMPLETION_EASY_COUNT = sizeof(COMPLETION_EASY) / sizeof(CompletionPuzzle);
const int COMPLETION_MEDIUM_COUNT = sizeof(COMPLETION_MEDIUM) / sizeof(CompletionPuzzle);
const int COMPLETION_HARD_COUNT = sizeof(COMPLETION_HARD) / sizeof(CompletionPuzzle);

// ============ COORDINATE PUZZLES - EASY ============
// shapes (0=circle, 1=square, 2=triangle, 3=star), positions, target, answer
const CoordinatePuzzle COORDINATE_EASY[] PROGMEM = {
    {{SHAPE_CIRCLE, SHAPE_SQUARE, SHAPE_TRIANGLE, (ShapeType)-1}, {2,3,5,0}, {1,3,4,0}, {{2,1},{3,1},{5,4},{2,3}}, 0, 0},
    {{SHAPE_SQUARE, SHAPE_TRIANGLE, SHAPE_STAR, (ShapeType)-1}, {1,4,6,0}, {0,2,5,0}, {{4,2},{1,0},{6,5},{4,3}}, 1, 1},
    {{SHAPE_CIRCLE, SHAPE_STAR, SHAPE_SQUARE, (ShapeType)-1}, {3,5,2,0}, {1,3,4,0}, {{2,4},{3,3},{3,1},{5,3}}, 2, 2},
    {{SHAPE_TRIANGLE, SHAPE_CIRCLE, SHAPE_STAR, (ShapeType)-1}, {4,2,6,0}, {0,2,4,0}, {{2,2},{4,0},{6,4},{2,3}}, 1, 1},
    {{SHAPE_SQUARE, SHAPE_STAR, SHAPE_CIRCLE, (ShapeType)-1}, {1,4,5,0}, {1,3,5,0}, {{1,1},{4,3},{5,5},{4,2}}, 0, 0},
};

const CoordinatePuzzle COORDINATE_MEDIUM[] PROGMEM = {
    {{SHAPE_CIRCLE, SHAPE_SQUARE, SHAPE_TRIANGLE, SHAPE_STAR}, {2,3,5,4}, {1,3,4,1}, {{2,1},{4,1},{5,4},{3,3}}, 0, 0},
    {{SHAPE_SQUARE, SHAPE_TRIANGLE, SHAPE_STAR, SHAPE_CIRCLE}, {1,4,6,3}, {0,2,5,3}, {{6,5},{3,3},{1,0},{4,2}}, 2, 2},
    {{SHAPE_CIRCLE, SHAPE_STAR, SHAPE_SQUARE, SHAPE_TRIANGLE}, {3,5,2,1}, {1,3,4,0}, {{1,0},{3,1},{2,4},{5,3}}, 3, 3},
    {{SHAPE_TRIANGLE, SHAPE_CIRCLE, SHAPE_STAR, SHAPE_SQUARE}, {4,2,6,1}, {0,2,4,5}, {{2,2},{4,0},{6,4},{1,5}}, 1, 1},
    {{SHAPE_SQUARE, SHAPE_STAR, SHAPE_CIRCLE, SHAPE_TRIANGLE}, {1,4,5,3}, {1,3,5,0}, {{5,5},{3,0},{1,1},{4,3}}, 2, 2},
};

const CoordinatePuzzle COORDINATE_HARD[] PROGMEM = {
    {{SHAPE_CIRCLE, SHAPE_SQUARE, SHAPE_TRIANGLE, SHAPE_STAR}, {2,3,5,1}, {1,3,4,5}, {{1,5},{2,1},{5,4},{3,3}}, 3, 3},
    {{SHAPE_SQUARE, SHAPE_TRIANGLE, SHAPE_STAR, SHAPE_CIRCLE}, {1,4,6,2}, {0,2,5,3}, {{4,2},{1,0},{6,5},{2,3}}, 1, 1},
    {{SHAPE_CIRCLE, SHAPE_STAR, SHAPE_SQUARE, SHAPE_TRIANGLE}, {3,5,2,4}, {1,3,4,0}, {{2,4},{3,1},{5,3},{4,0}}, 2, 2},
    {{SHAPE_TRIANGLE, SHAPE_CIRCLE, SHAPE_STAR, SHAPE_SQUARE}, {4,2,6,1}, {0,2,4,5}, {{4,0},{2,2},{6,4},{1,5}}, 0, 0},
    {{SHAPE_SQUARE, SHAPE_STAR, SHAPE_CIRCLE, SHAPE_TRIANGLE}, {1,4,5,3}, {1,3,5,2}, {{4,3},{1,1},{5,5},{3,2}}, 1, 1},
};

const int COORDINATE_EASY_COUNT = sizeof(COORDINATE_EASY) / sizeof(CoordinatePuzzle);
const int COORDINATE_MEDIUM_COUNT = sizeof(COORDINATE_MEDIUM) / sizeof(CoordinatePuzzle);
const int COORDINATE_HARD_COUNT = sizeof(COORDINATE_HARD) / sizeof(CoordinatePuzzle);

// ============ HELPER FUNCTIONS ============

void copyPuzzle(LogicPuzzle& dest, const LogicPuzzle& src) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            dest.grid1[i][j] = src.grid1[i][j];
            dest.grid2[i][j] = src.grid2[i][j];
            dest.result[i][j] = src.result[i][j];
        }
    }
    dest.operation = src.operation;
    dest.answer = src.answer;
}

int loadFromBank(Difficulty difficulty, LogicPuzzle* destination, int maxCount) {
    const LogicPuzzle* sourceBank;
    int bankSize;
    
    switch(difficulty) {
        case EASY:
            sourceBank = LOGIC_EASY;
            bankSize = LOGIC_EASY_COUNT;
            break;
        case MEDIUM:
            sourceBank = LOGIC_MEDIUM;
            bankSize = LOGIC_MEDIUM_COUNT;
            break;
        case HARD:
            sourceBank = LOGIC_HARD;
            bankSize = LOGIC_HARD_COUNT;
            break;
        default:
            sourceBank = LOGIC_EASY;
            bankSize = LOGIC_EASY_COUNT;
    }
    
    if (bankSize == 0) return 0;
    
    // Shuffle indices
    int indices[bankSize];
    for (int i = 0; i < bankSize; i++) {
        indices[i] = i;
    }
    
    // Fisher-Yates shuffle
    for (int i = bankSize - 1; i > 0; i--) {
        int j = random(0, i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
    
    // Load puzzles
    int toLoad = min(maxCount, bankSize);
    for (int i = 0; i < toLoad; i++) {
        copyPuzzle(destination[i], sourceBank[indices[i]]);
    }
    
    return toLoad;
}

void copyCompletionPuzzle(CompletionPuzzle& dest, const CompletionPuzzle& src) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            dest.initialGrid[i][j] = src.initialGrid[i][j];
            dest.answerGrid[i][j] = src.answerGrid[i][j];
        }
    }
    dest.filledCount = src.filledCount;
    dest.targetNumber = src.targetNumber;
    dest.missingCount = src.missingCount;
}

int loadCompletionFromBank(Difficulty difficulty, CompletionPuzzle* destination, int maxCount) {
    const CompletionPuzzle* sourceBank;
    int bankSize;
    
    switch(difficulty) {
        case EASY:
            sourceBank = COMPLETION_EASY;
            bankSize = COMPLETION_EASY_COUNT;
            break;
        case MEDIUM:
            sourceBank = COMPLETION_MEDIUM;
            bankSize = COMPLETION_MEDIUM_COUNT;
            break;
        case HARD:
            sourceBank = COMPLETION_HARD;
            bankSize = COMPLETION_HARD_COUNT;
            break;
        default:
            sourceBank = COMPLETION_EASY;
            bankSize = COMPLETION_EASY_COUNT;
    }
    
    if (bankSize == 0) return 0;
    
    // Shuffle indices
    int indices[bankSize];
    for (int i = 0; i < bankSize; i++) {
        indices[i] = i;
    }
    
    // Fisher-Yates shuffle
    for (int i = bankSize - 1; i > 0; i--) {
        int j = random(0, i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
    
    // Load puzzles
    int toLoad = min(maxCount, bankSize);
    for (int i = 0; i < toLoad; i++) {
        copyCompletionPuzzle(destination[i], sourceBank[indices[i]]);
    }
    
    return toLoad;
}

void copyCoordinatePuzzle(CoordinatePuzzle& dest, const CoordinatePuzzle& src) {
    for (int i = 0; i < 4; i++) {
        dest.shapes[i] = src.shapes[i];
        dest.shapePosX[i] = src.shapePosX[i];
        dest.shapePosY[i] = src.shapePosY[i];
        dest.options[i].x = src.options[i].x;
        dest.options[i].y = src.options[i].y;
    }
    dest.correctOption = src.correctOption;
    dest.targetShapeIndex = src.targetShapeIndex;
}

int loadCoordinateFromBank(Difficulty difficulty, CoordinatePuzzle* destination, int maxCount) {
    const CoordinatePuzzle* sourceBank;
    int bankSize;
    
    switch(difficulty) {
        case EASY:
            sourceBank = COORDINATE_EASY;
            bankSize = COORDINATE_EASY_COUNT;
            break;
        case MEDIUM:
            sourceBank = COORDINATE_MEDIUM;
            bankSize = COORDINATE_MEDIUM_COUNT;
            break;
        case HARD:
            sourceBank = COORDINATE_HARD;
            bankSize = COORDINATE_HARD_COUNT;
            break;
        default:
            sourceBank = COORDINATE_EASY;
            bankSize = COORDINATE_EASY_COUNT;
    }
    
    if (bankSize == 0) return 0;
    
    // Shuffle indices
    int indices[bankSize];
    for (int i = 0; i < bankSize; i++) {
        indices[i] = i;
    }
    
    // Fisher-Yates shuffle
    for (int i = bankSize - 1; i > 0; i--) {
        int j = random(0, i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
    
    // Load puzzles
    int toLoad = min(maxCount, bankSize);
    for (int i = 0; i < toLoad; i++) {
        copyCoordinatePuzzle(destination[i], sourceBank[indices[i]]);
    }
    
    return toLoad;
}

} // namespace PuzzleBank

#endif // PUZZLE_BANK_H