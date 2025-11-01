#ifndef PUZZLE_BANK_H
#define PUZZLE_BANK_H

#include <Arduino.h>
#include "config.h"
#include "puzzle_logic.h"
#include "puzzle_mirror.h"
#include "puzzle_counting.h"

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

} // namespace PuzzleBank

#endif // PUZZLE_BANK_H