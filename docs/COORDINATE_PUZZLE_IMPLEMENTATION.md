# Coordinate Extraction Puzzle Implementation

## Overview
A new puzzle game type has been added: **Coordinate Extraction Puzzle**. This game challenges players to identify the coordinates of specific shapes on a grid using a coordinate system (X: 1-6, Y: A-F).

## Features

### Game Mechanics
- **Grid Display**: 6x6 coordinate grid with X-axis labeled 1-6 and Y-axis labeled A-F
- **Shapes**: Four different shapes can appear on the grid:
  - Circle (○)
  - Square (□)
  - Triangle (△)
  - Star (✶)
- **Gameplay**: Player must identify the coordinates of a specific shape
- **Multiple Choice**: 4 answer options (A, B, C, D) with coordinates in format "XY" (e.g., "2B", "5E")
- **Navigation**: Use joystick left/right to select answer, button press to submit

### Difficulty Levels
- **Easy**: 3 shapes on grid, 30 seconds per question
- **Medium**: 4 shapes on grid, 20 seconds per question
- **Hard**: 4 shapes on grid, 15 seconds per question

### Online/Offline Support
- **Online Mode**: Loads puzzles from puzzle.json via HTTPS
- **Offline Mode**: Falls back to locally stored puzzles in puzzle_bank.h
- **Random Generation**: Generates random puzzles if both online and offline sources fail

## Implementation Details

### Files Created
1. **include/puzzle_coordinate.h**
   - CoordinatePuzzle structure
   - PuzzleCoordinate class for puzzle management
   - Shape types enum (SHAPE_CIRCLE, SHAPE_SQUARE, SHAPE_TRIANGLE, SHAPE_STAR)

### Files Modified
1. **docs/puzzle.json**
   - Added coordinate_easy (15 puzzles)
   - Added coordinate_medium (10 puzzles)
   - Added coordinate_hard (10 puzzles)

2. **include/puzzle_bank.h**
   - Added offline coordinate puzzle banks
   - Added loadCoordinateFromBank() function

3. **include/game_state.h**
   - Added GAME_COORDINATE to GameType enum

4. **include/storage.h**
   - Added coordinate game statistics
   - Added getHighScoreCoordinate(), getTotalGamesCoordinate(), etc.

5. **include/config.h**
   - Updated EEPROM addresses for coordinate game stats

6. **include/puzzle_loader.h**
   - Added loadCoordinatePuzzles() function
   - Added parseCoordinateArray() function

7. **include/ui.h**
   - Added showCoordinatePuzzle() display function
   - Added drawShape() helper function
   - Added drawCoordinateGrid() helper function
   - Updated showGameSelect() to include Coordinate Puzzle option
   - Updated showStats() to include coordinate statistics

8. **src/main.cpp**
   - Added coordinate puzzle initialization in startGame()
   - Updated game select menu to support 5 game types
   - Updated handleGameplayCounting() to support coordinate puzzles
   - Updated checkAnswer() to validate coordinate puzzle answers
   - Updated endGame() to save coordinate game statistics
   - Updated handleStats() to display coordinate game stats

## Puzzle JSON Format

```json
{
  "id": "COORD_E_001",
  "shapes": [0, 1, 2, -1],
  "positions": [
    {"shape": 0, "x": 2, "y": 1},
    {"shape": 1, "x": 3, "y": 3},
    {"shape": 2, "x": 5, "y": 4}
  ],
  "target_shape": 0,
  "answer": {"x": 2, "y": 1}
}
```

Where:
- `shapes`: Array of 4 shape types (0=circle, 1=square, 2=triangle, 3=star, -1=no shape)
- `positions`: Array of shape positions on the grid
- `target_shape`: Index of the shape to find
- `answer`: Correct coordinate position

## User Interface

### Display Layout
```
Q1/5  T:30s  S:0        (Header)
Find: Circle             (Target shape)
  y                      (Grid with shapes)
F ┌─┬─┬─┬─┬─┬─┐
E │ │ │ │ │▲│ │         A: 2B
D │ │ │■│ │ │ │         B: 3D
C │ │ │ │ │ │ │         C: 5E
B │ │○│ │★│ │ │       > D: 5E <
A │ │ │ │ │ │ │
  └─┴─┴─┴─┴─┴─┘
x 1 2 3 4 5 6
```

## Statistics Storage
Coordinate game statistics are stored in EEPROM:
- High Score: EEPROM address 16-19
- Total Games: EEPROM address 36-39

## Testing
To test the coordinate puzzle:
1. Navigate to Main Menu
2. Select "Play Game"
3. Select "Coordinate Puzzle"
4. Choose difficulty
5. Use joystick to select answer (left/right navigation)
6. Press button to submit answer

## Notes
- Answer options are automatically generated with 3 wrong answers
- Wrong answers are strategically placed (same X or same Y as correct answer)
- Options are shuffled to randomize placement
- Grid drawing is optimized for 128x64 OLED display
- Shapes are drawn using filled primitives (circles, rectangles, triangles)

## Future Enhancements
- Add more shapes (pentagon, hexagon, etc.)
- Add color-coded shapes (if color display available)
- Add time attack mode
- Add shape counting challenges
- Add multiple shape identification in one puzzle

