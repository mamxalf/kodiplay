#ifndef GAME_STATE_H
#define GAME_STATE_H

enum GameState {
    STATE_MENU,
    STATE_GAME_SELECT,
    STATE_DIFFICULTY,
    STATE_PLAYING,
    STATE_FEEDBACK,
    STATE_GAMEOVER,
    STATE_STATS
};

enum GameType {
    GAME_LOGIC,
    GAME_MIRROR,
    GAME_COUNTING,
    GAME_COMPLETION,
    GAME_COORDINATE
};

enum Difficulty {
    EASY,
    MEDIUM,
    HARD
};

struct GameContext {
    GameState state;
    GameType gameType;
    Difficulty difficulty;
    
    int score;
    int currentQuestion;
    int totalQuestions;
    int selectedAnswer;
    int selectedMenuItem;
    
    unsigned long questionStartTime;
    int timeRemaining;
    int timeLimit;
    
    bool answerCorrect;
    bool gameActive;
    
    // Animation
    int animFrame;
    unsigned long lastAnimTime;
    
    // Input timing
    unsigned long lastMoveTime;
    unsigned long lastButtonTime;
};

class GameStateManager {
public:
    static void init();
    static void setState(GameState newState);
    static GameState getState();
    static void setGameType(GameType type);
    static GameType getGameType();
    static void setDifficulty(Difficulty diff);
    static Difficulty getDifficulty();
    
    static GameContext& getContext();
    static void resetGame();
    
private:
    static GameContext context;
};

// Static variable definition
GameContext GameStateManager::context;

void GameStateManager::init() {
    context.state = STATE_MENU;
    context.gameType = GAME_LOGIC;
    context.difficulty = EASY;
    context.score = 0;
    context.currentQuestion = 0;
    context.totalQuestions = 5;
    context.selectedAnswer = 0;
    context.selectedMenuItem = 0;
    context.questionStartTime = 0;
    context.timeRemaining = 30;
    context.timeLimit = 30;
    context.answerCorrect = false;
    context.gameActive = false;
    context.animFrame = 0;
    context.lastAnimTime = 0;
    context.lastMoveTime = 0;
    context.lastButtonTime = 0;
}

void GameStateManager::setState(GameState newState) {
    context.state = newState;
}

GameState GameStateManager::getState() {
    return context.state;
}

void GameStateManager::setGameType(GameType type) {
    context.gameType = type;
}

GameType GameStateManager::getGameType() {
    return context.gameType;
}

void GameStateManager::setDifficulty(Difficulty diff) {
    context.difficulty = diff;
    
    // Set puzzle count and time based on difficulty
    switch(diff) {
        case EASY:
            context.totalQuestions = EASY_PUZZLES;
            context.timeLimit = EASY_TIME;
            break;
        case MEDIUM:
            context.totalQuestions = MEDIUM_PUZZLES;
            context.timeLimit = MEDIUM_TIME;
            break;
        case HARD:
            context.totalQuestions = HARD_PUZZLES;
            context.timeLimit = HARD_TIME;
            break;
    }
}

Difficulty GameStateManager::getDifficulty() {
    return context.difficulty;
}

GameContext& GameStateManager::getContext() {
    return context;
}

void GameStateManager::resetGame() {
    context.score = 0;
    context.currentQuestion = 0;
    context.selectedAnswer = 0;
    context.questionStartTime = millis();
    context.timeRemaining = context.timeLimit;
    context.answerCorrect = false;
    context.gameActive = true;
}

#endif // GAME_STATE_H
