#ifndef PUZZLE_COORDINATE_H
#define PUZZLE_COORDINATE_H

#include <Arduino.h>
#include "config.h"
#include "game_state.h"

// Shape types for coordinate puzzles
enum ShapeType {
    SHAPE_CIRCLE = 0,
    SHAPE_SQUARE = 1,
    SHAPE_TRIANGLE = 2,
    SHAPE_STAR = 3
};

// Coordinate puzzle structure
struct CoordinatePuzzle {
    ShapeType shapes[4];       // 4 shapes to identify
    int shapePosX[4];          // X position (1-6) for each shape
    int shapePosY[4];          // Y position (A-F) for each shape
    
    // Multiple choice answers
    struct Answer {
        int x;                 // X coordinate (1-6)
        int y;                 // Y coordinate (0-5 representing A-F)
    };
    
    Answer options[4];         // 4 answer options
    int correctOption;         // Index of correct answer (0-3)
    int targetShapeIndex;      // Which shape (0-3) is being asked about
};

class PuzzleCoordinate {
public:
    static void generatePuzzles(int count, Difficulty difficulty);
    static CoordinatePuzzle& getPuzzle(int index);
    static int getTotalPuzzles();
    static CoordinatePuzzle* getPuzzleArray();
    static void setPuzzleCount(int count);
    
private:
    static CoordinatePuzzle puzzles[HARD_PUZZLES];
    static int puzzleCount;
    
    static void generateUniquePositions(CoordinatePuzzle& puzzle);
    static void generateAnswerOptions(CoordinatePuzzle& puzzle);
    static bool isPositionUsed(int x, int y, CoordinatePuzzle& puzzle, int checkUpTo);
};

// Static variable definitions
CoordinatePuzzle PuzzleCoordinate::puzzles[HARD_PUZZLES];
int PuzzleCoordinate::puzzleCount = 0;

void PuzzleCoordinate::generatePuzzles(int count, Difficulty difficulty) {
    puzzleCount = count;
    
    for (int p = 0; p < count; p++) {
        CoordinatePuzzle& puzzle = puzzles[p];
        
        // Determine number of shapes based on difficulty
        int shapeCount = 4;
        switch(difficulty) {
            case EASY:
                shapeCount = 3; // Only 3 shapes for easy
                break;
            case MEDIUM:
                shapeCount = 4; // 4 shapes for medium
                break;
            case HARD:
                shapeCount = 4; // 4 shapes for hard
                break;
        }
        
        // Randomly select shapes
        for (int i = 0; i < 4; i++) {
            if (i < shapeCount) {
                puzzle.shapes[i] = (ShapeType)random(0, 4);
            } else {
                puzzle.shapes[i] = (ShapeType)-1; // No shape
            }
        }
        
        // Generate unique positions for shapes
        generateUniquePositions(puzzle);
        
        // Select which shape to ask about (only from active shapes)
        puzzle.targetShapeIndex = random(0, shapeCount);
        
        // Generate answer options
        generateAnswerOptions(puzzle);
    }
}

void PuzzleCoordinate::generateUniquePositions(CoordinatePuzzle& puzzle) {
    // Generate 4 unique positions on the grid
    for (int i = 0; i < 4; i++) {
        bool unique = false;
        int attempts = 0;
        
        while (!unique && attempts < 50) {
            puzzle.shapePosX[i] = random(1, 7);  // 1-6
            puzzle.shapePosY[i] = random(0, 6);  // 0-5 (A-F)
            
            // Check if position is already used
            unique = !isPositionUsed(puzzle.shapePosX[i], puzzle.shapePosY[i], puzzle, i);
            attempts++;
        }
    }
}

bool PuzzleCoordinate::isPositionUsed(int x, int y, CoordinatePuzzle& puzzle, int checkUpTo) {
    for (int i = 0; i < checkUpTo; i++) {
        if (puzzle.shapePosX[i] == x && puzzle.shapePosY[i] == y) {
            return true;
        }
    }
    return false;
}

void PuzzleCoordinate::generateAnswerOptions(CoordinatePuzzle& puzzle) {
    // Get the correct answer
    int correctX = puzzle.shapePosX[puzzle.targetShapeIndex];
    int correctY = puzzle.shapePosY[puzzle.targetShapeIndex];
    
    // Place correct answer in random position
    puzzle.correctOption = random(0, 4);
    puzzle.options[puzzle.correctOption].x = correctX;
    puzzle.options[puzzle.correctOption].y = correctY;
    
    // Generate 3 wrong answers
    bool usedPositions[7][6] = {false}; // Track used positions
    usedPositions[correctX][correctY] = true;
    
    for (int i = 0; i < 4; i++) {
        if (i == puzzle.correctOption) continue;
        
        bool unique = false;
        int attempts = 0;
        
        while (!unique && attempts < 50) {
            // Generate wrong answer near correct answer
            int strategy = random(0, 3);
            int wrongX, wrongY;
            
            if (strategy == 0) {
                // Same X, different Y
                wrongX = correctX;
                wrongY = random(0, 6);
            } else if (strategy == 1) {
                // Same Y, different X
                wrongX = random(1, 7);
                wrongY = correctY;
            } else {
                // Completely random
                wrongX = random(1, 7);
                wrongY = random(0, 6);
            }
            
            // Check if this position is unique
            if (!usedPositions[wrongX][wrongY]) {
                puzzle.options[i].x = wrongX;
                puzzle.options[i].y = wrongY;
                usedPositions[wrongX][wrongY] = true;
                unique = true;
            }
            
            attempts++;
        }
    }
}

CoordinatePuzzle& PuzzleCoordinate::getPuzzle(int index) {
    if (index < 0 || index >= puzzleCount) {
        index = 0;
    }
    return puzzles[index];
}

int PuzzleCoordinate::getTotalPuzzles() {
    return puzzleCount;
}

CoordinatePuzzle* PuzzleCoordinate::getPuzzleArray() {
    return puzzles;
}

void PuzzleCoordinate::setPuzzleCount(int count) {
    puzzleCount = count;
}

#endif // PUZZLE_COORDINATE_H

