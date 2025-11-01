#ifndef STORAGE_H
#define STORAGE_H

#include <EEPROM.h>
#include "config.h"

class Storage {
public:
    static void init();
    
    // Logic Game
    static int getHighScoreLogic();
    static void setHighScoreLogic(int score);
    static int getTotalGamesLogic();
    static void incrementTotalGamesLogic();
    
    // Mirror Game
    static int getHighScoreMirror();
    static void setHighScoreMirror(int score);
    static int getTotalGamesMirror();
    static void incrementTotalGamesMirror();

    // Counting Game
    static int getHighScoreCounting();
    static void setHighScoreCounting(int score);
    static int getTotalGamesCounting();
    static void incrementTotalGamesCounting();
    
    // Completion Game
    static int getHighScoreCompletion();
    static void setHighScoreCompletion(int score);
    static int getTotalGamesCompletion();
    static void incrementTotalGamesCompletion();
    
    // Coordinate Game
    static int getHighScoreCoordinate();
    static void setHighScoreCoordinate(int score);
    static int getTotalGamesCoordinate();
    static void incrementTotalGamesCoordinate();
    
    static void reset();
    
private:
    static int highScoreLogic;
    static int highScoreMirror;
    static int highScoreCounting;
    static int highScoreCompletion;
    static int highScoreCoordinate;
    static int totalGamesLogic;
    static int totalGamesMirror;
    static int totalGamesCounting;
    static int totalGamesCompletion;
    static int totalGamesCoordinate;
    
    static void save();
    static void load();
    static bool isValidData(int value, int min, int max);
};

// Static variable definitions
int Storage::highScoreLogic = 0;
int Storage::highScoreMirror = 0;
int Storage::highScoreCounting = 0;
int Storage::highScoreCompletion = 0;
int Storage::highScoreCoordinate = 0;
int Storage::totalGamesLogic = 0;
int Storage::totalGamesMirror = 0;
int Storage::totalGamesCounting = 0;
int Storage::totalGamesCompletion = 0;
int Storage::totalGamesCoordinate = 0;

void Storage::init() {
    EEPROM.begin(EEPROM_SIZE);
    load();
}

void Storage::load() {
    EEPROM.get(HIGH_SCORE_LOGIC_ADDR, highScoreLogic);
    EEPROM.get(HIGH_SCORE_MIRROR_ADDR, highScoreMirror);
    EEPROM.get(HIGH_SCORE_COUNTING_ADDR, highScoreCounting);
    EEPROM.get(HIGH_SCORE_COMPLETION_ADDR, highScoreCompletion);
    EEPROM.get(HIGH_SCORE_COORDINATE_ADDR, highScoreCoordinate);
    EEPROM.get(TOTAL_GAMES_LOGIC_ADDR, totalGamesLogic);
    EEPROM.get(TOTAL_GAMES_MIRROR_ADDR, totalGamesMirror);
    EEPROM.get(TOTAL_GAMES_COUNTING_ADDR, totalGamesCounting);
    EEPROM.get(TOTAL_GAMES_COMPLETION_ADDR, totalGamesCompletion);
    EEPROM.get(TOTAL_GAMES_COORDINATE_ADDR, totalGamesCoordinate);
    
    // Validate data
    if (!isValidData(highScoreLogic, 0, 1000)) highScoreLogic = 0;
    if (!isValidData(highScoreMirror, 0, 1000)) highScoreMirror = 0;
    if (!isValidData(highScoreCounting, 0, 1000)) highScoreCounting = 0;
    if (!isValidData(highScoreCompletion, 0, 1000)) highScoreCompletion = 0;
    if (!isValidData(highScoreCoordinate, 0, 1000)) highScoreCoordinate = 0;
    if (!isValidData(totalGamesLogic, 0, 10000)) totalGamesLogic = 0;
    if (!isValidData(totalGamesMirror, 0, 10000)) totalGamesMirror = 0;
    if (!isValidData(totalGamesCounting, 0, 10000)) totalGamesCounting = 0;
    if (!isValidData(totalGamesCompletion, 0, 10000)) totalGamesCompletion = 0;
    if (!isValidData(totalGamesCoordinate, 0, 10000)) totalGamesCoordinate = 0;
}

void Storage::save() {
    EEPROM.put(HIGH_SCORE_LOGIC_ADDR, highScoreLogic);
    EEPROM.put(HIGH_SCORE_MIRROR_ADDR, highScoreMirror);
    EEPROM.put(HIGH_SCORE_COUNTING_ADDR, highScoreCounting);
    EEPROM.put(HIGH_SCORE_COMPLETION_ADDR, highScoreCompletion);
    EEPROM.put(HIGH_SCORE_COORDINATE_ADDR, highScoreCoordinate);
    EEPROM.put(TOTAL_GAMES_LOGIC_ADDR, totalGamesLogic);
    EEPROM.put(TOTAL_GAMES_MIRROR_ADDR, totalGamesMirror);
    EEPROM.put(TOTAL_GAMES_COUNTING_ADDR, totalGamesCounting);
    EEPROM.put(TOTAL_GAMES_COMPLETION_ADDR, totalGamesCompletion);
    EEPROM.put(TOTAL_GAMES_COORDINATE_ADDR, totalGamesCoordinate);
    EEPROM.commit();
}

bool Storage::isValidData(int value, int min, int max) {
    return (value >= min && value <= max);
}

int Storage::getHighScoreLogic() {
    return highScoreLogic;
}

void Storage::setHighScoreLogic(int score) {
    if (score > highScoreLogic) {
        highScoreLogic = score;
        save();
    }
}

int Storage::getTotalGamesLogic() {
    return totalGamesLogic;
}

void Storage::incrementTotalGamesLogic() {
    totalGamesLogic++;
    save();
}

int Storage::getHighScoreMirror() {
    return highScoreMirror;
}

void Storage::setHighScoreMirror(int score) {
    if (score > highScoreMirror) {
        highScoreMirror = score;
        save();
    }
}

int Storage::getTotalGamesMirror() {
    return totalGamesMirror;
}

void Storage::incrementTotalGamesMirror() {
    totalGamesMirror++;
    save();
}

void Storage::reset() {
    highScoreLogic = 0;
    highScoreMirror = 0;
    highScoreCounting = 0;
    highScoreCompletion = 0;
    highScoreCoordinate = 0;
    totalGamesLogic = 0;
    totalGamesMirror = 0;
    totalGamesCounting = 0;
    totalGamesCompletion = 0;
    totalGamesCoordinate = 0;
    save();
}

int Storage::getHighScoreCounting() {
    return highScoreCounting;
}

void Storage::setHighScoreCounting(int score) {
    if (score > highScoreCounting) {
        highScoreCounting = score;
        save();
    }
}

int Storage::getTotalGamesCounting() {
    return totalGamesCounting;
}

void Storage::incrementTotalGamesCounting() {
    totalGamesCounting++;
    save();
}

int Storage::getHighScoreCompletion() {
    return highScoreCompletion;
}

void Storage::setHighScoreCompletion(int score) {
    if (score > highScoreCompletion) {
        highScoreCompletion = score;
        save();
    }
}

int Storage::getTotalGamesCompletion() {
    return totalGamesCompletion;
}

void Storage::incrementTotalGamesCompletion() {
    totalGamesCompletion++;
    save();
}

int Storage::getHighScoreCoordinate() {
    return highScoreCoordinate;
}

void Storage::setHighScoreCoordinate(int score) {
    if (score > highScoreCoordinate) {
        highScoreCoordinate = score;
        save();
    }
}

int Storage::getTotalGamesCoordinate() {
    return totalGamesCoordinate;
}

void Storage::incrementTotalGamesCoordinate() {
    totalGamesCoordinate++;
    save();
}

#endif // STORAGE_H
