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

} // namespace PuzzleBank

#endif // PUZZLE_BANK_H