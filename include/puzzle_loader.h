#ifndef PUZZLE_LOADER_H
#define PUZZLE_LOADER_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "puzzle_logic.h"
#include "puzzle_completion.h"
#include "puzzle_coordinate.h"
#include "puzzle_bank.h"

class PuzzleLoader {
public:
    enum LoadStatus {
        NOT_INITIALIZED,
        WIFI_FAILED,
        DOWNLOAD_FAILED,
        ONLINE_SUCCESS,
        OFFLINE_MODE
    };
    
    static bool init();
    static LoadStatus getStatus();
    static String getStatusMessage();
    static bool loadLogicPuzzles(Difficulty difficulty, LogicPuzzle* destination, int count);
    static bool loadCompletionPuzzles(Difficulty difficulty, CompletionPuzzle* destination, int count);
    static bool loadCoordinatePuzzles(Difficulty difficulty, CoordinatePuzzle* destination, int count);
    static void disconnect();
    
private:
    static LoadStatus status;
    static String statusMessage;
    static DynamicJsonDocument* puzzleData;
    static bool wifiConnected;
    
    static bool connectWiFi();
    static bool downloadPuzzles();
    static bool parseJSON(String jsonString);
    static int parsePuzzleArray(JsonArray arr, LogicPuzzle* dest, int maxCount);
    static int parseCompletionArray(JsonArray arr, CompletionPuzzle* dest, int maxCount);
    static int parseCoordinateArray(JsonArray arr, CoordinatePuzzle* dest, int maxCount);
};

// Static variables
PuzzleLoader::LoadStatus PuzzleLoader::status = NOT_INITIALIZED;
String PuzzleLoader::statusMessage = "";
DynamicJsonDocument* PuzzleLoader::puzzleData = nullptr;
bool PuzzleLoader::wifiConnected = false;

bool PuzzleLoader::init() {
    Serial.println("\n=== Puzzle Loader Init ===");
    
    if (!ENABLE_ONLINE_PUZZLES) {
        Serial.println("Online puzzles disabled in config");
        status = OFFLINE_MODE;
        statusMessage = "Offline mode";
        return false;
    }
    
    puzzleData = new DynamicJsonDocument(16384); // 16KB
    
    if (connectWiFi()) {
        if (downloadPuzzles()) {
            status = ONLINE_SUCCESS;
            statusMessage = "Online puzzles loaded";
            Serial.println("✓ Online puzzles ready!");
            return true;
        } else {
            status = DOWNLOAD_FAILED;
            statusMessage = "Download failed, using offline";
            Serial.println("✗ Download failed, fallback to offline");
            return false;
        }
    } else {
        status = WIFI_FAILED;
        statusMessage = "WiFi failed, using offline";
        Serial.println("✗ WiFi failed, fallback to offline");
        return false;
    }
}

bool PuzzleLoader::connectWiFi() {
    Serial.print("Connecting to WiFi");
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    unsigned long startTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startTime < WIFI_TIMEOUT_MS) {
        delay(500);
        Serial.print(".");
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n✓ WiFi connected!");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        wifiConnected = true;
        return true;
    } else {
        Serial.println("\n✗ WiFi timeout");
        wifiConnected = false;
        return false;
    }
}

bool PuzzleLoader::downloadPuzzles() {
    if (!wifiConnected) return false;
    
    HTTPClient http;
    http.setTimeout(DOWNLOAD_TIMEOUT_MS);
    
    Serial.print("Downloading from: ");
    Serial.println(PUZZLE_SERVER_URL);
    
    http.begin(PUZZLE_SERVER_URL);
    int httpCode = http.GET();
    
    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        Serial.printf("✓ Downloaded %d bytes\n", payload.length());
        
        bool parsed = parseJSON(payload);
        http.end();
        return parsed;
    } else {
        Serial.printf("✗ HTTP error: %d\n", httpCode);
        statusMessage = "HTTP error: " + String(httpCode);
        http.end();
        return false;
    }
}

bool PuzzleLoader::parseJSON(String jsonString) {
    DeserializationError error = deserializeJson(*puzzleData, jsonString);
    
    if (error) {
        Serial.print("✗ JSON parse error: ");
        Serial.println(error.c_str());
        statusMessage = "Parse error: " + String(error.c_str());
        return false;
    }
    
    Serial.println("✓ JSON parsed successfully");
    return true;
}

bool PuzzleLoader::loadLogicPuzzles(Difficulty difficulty, LogicPuzzle* destination, int count) {
    // Try online first if available
    if (status == ONLINE_SUCCESS && puzzleData != nullptr) {
        const char* key;
        switch(difficulty) {
            case EASY: key = "logic_easy"; break;
            case MEDIUM: key = "logic_medium"; break;
            case HARD: key = "logic_hard"; break;
            default: key = "logic_easy";
        }
        
        if ((*puzzleData).containsKey(key)) {
            JsonArray arr = (*puzzleData)[key].as<JsonArray>();
            int loaded = parsePuzzleArray(arr, destination, count);
            
            if (loaded > 0) {
                Serial.printf("✓ Loaded %d online puzzles\n", loaded);
                return true;
            }
        }
    }
    
    // Fallback to offline bank
    Serial.println("→ Using offline puzzle bank");
    int loaded = PuzzleBank::loadFromBank(difficulty, destination, count);
    Serial.printf("✓ Loaded %d offline puzzles\n", loaded);
    return loaded > 0;
}

int PuzzleLoader::parsePuzzleArray(JsonArray arr, LogicPuzzle* dest, int maxCount) {
    int count = min((int)arr.size(), maxCount);
    
    for (int i = 0; i < count; i++) {
        JsonObject obj = arr[i];
        
        // Parse grids
        JsonArray grid1 = obj["grid1"];
        JsonArray grid2 = obj["grid2"];
        JsonArray result = obj["result"];
        
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                dest[i].grid1[r][c] = grid1[r][c];
                dest[i].grid2[r][c] = grid2[r][c];
                dest[i].result[r][c] = result[r][c];
            }
        }
        
        dest[i].operation = obj["operation"].as<String>()[0];
        dest[i].answer = obj["answer"];
    }
    
    return count;
}

bool PuzzleLoader::loadCompletionPuzzles(Difficulty difficulty, CompletionPuzzle* destination, int count) {
    // Try online first if available
    if (status == ONLINE_SUCCESS && puzzleData != nullptr) {
        const char* key;
        switch(difficulty) {
            case EASY: key = "completion_easy"; break;
            case MEDIUM: key = "completion_medium"; break;
            case HARD: key = "completion_hard"; break;
            default: key = "completion_easy";
        }
        
        if ((*puzzleData).containsKey(key)) {
            JsonArray arr = (*puzzleData)[key].as<JsonArray>();
            int loaded = parseCompletionArray(arr, destination, count);
            
            if (loaded > 0) {
                Serial.printf("✓ Loaded %d online completion puzzles\n", loaded);
                return true;
            }
        }
    }
    
    // Fallback to offline bank
    Serial.println("→ Using offline completion puzzle bank");
    int loaded = PuzzleBank::loadCompletionFromBank(difficulty, destination, count);
    Serial.printf("✓ Loaded %d offline completion puzzles\n", loaded);
    return loaded > 0;
}

int PuzzleLoader::parseCompletionArray(JsonArray arr, CompletionPuzzle* dest, int maxCount) {
    int count = min((int)arr.size(), maxCount);
    
    for (int i = 0; i < count; i++) {
        JsonObject obj = arr[i];
        
        // Clear grids first
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                dest[i].initialGrid[r][c] = 0;
                dest[i].answerGrid[r][c] = 0;
            }
        }
        
        // Parse grid (values: 0=empty, 1=locked filled, 2=should be filled by user)
        JsonArray grid = obj["grid"];
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                int val = grid[r][c];
                if (val == 1) {
                    // Locked filled cell
                    dest[i].initialGrid[r][c] = 1;
                    dest[i].answerGrid[r][c] = 1;
                } else if (val == 2) {
                    // Cell that user should fill
                    dest[i].answerGrid[r][c] = 1;
                }
            }
        }
        
        dest[i].filledCount = obj["filled"];
        dest[i].targetNumber = obj["target"];
        dest[i].missingCount = obj["answer"];
    }
    
    return count;
}

PuzzleLoader::LoadStatus PuzzleLoader::getStatus() {
    return status;
}

String PuzzleLoader::getStatusMessage() {
    return statusMessage;
}

bool PuzzleLoader::loadCoordinatePuzzles(Difficulty difficulty, CoordinatePuzzle* destination, int count) {
    // Try online first if available
    if (status == ONLINE_SUCCESS && puzzleData != nullptr) {
        const char* key;
        switch(difficulty) {
            case EASY: key = "coordinate_easy"; break;
            case MEDIUM: key = "coordinate_medium"; break;
            case HARD: key = "coordinate_hard"; break;
            default: key = "coordinate_easy";
        }
        
        if ((*puzzleData).containsKey(key)) {
            JsonArray arr = (*puzzleData)[key].as<JsonArray>();
            int loaded = parseCoordinateArray(arr, destination, count);
            
            if (loaded > 0) {
                Serial.printf("✓ Loaded %d online coordinate puzzles\n", loaded);
                return true;
            }
        }
    }
    
    // Fallback to offline bank
    Serial.println("→ Using offline coordinate puzzle bank");
    int loaded = PuzzleBank::loadCoordinateFromBank(difficulty, destination, count);
    Serial.printf("✓ Loaded %d offline coordinate puzzles\n", loaded);
    return loaded > 0;
}

int PuzzleLoader::parseCoordinateArray(JsonArray arr, CoordinatePuzzle* dest, int maxCount) {
    int count = min((int)arr.size(), maxCount);
    
    for (int i = 0; i < count; i++) {
        JsonObject obj = arr[i];
        
        // Parse shapes array
        JsonArray shapesArr = obj["shapes"];
        for (int j = 0; j < 4; j++) {
            dest[i].shapes[j] = (ShapeType)(int)shapesArr[j];
        }
        
        // Parse positions
        JsonArray positions = obj["positions"];
        for (int j = 0; j < positions.size() && j < 4; j++) {
            JsonObject pos = positions[j];
            int shapeIdx = pos["shape"];
            dest[i].shapePosX[shapeIdx] = pos["x"];
            dest[i].shapePosY[shapeIdx] = pos["y"];
        }
        
        // Parse target shape index
        dest[i].targetShapeIndex = obj["target_shape"];
        
        // Parse correct answer
        JsonObject answer = obj["answer"];
        int correctX = answer["x"];
        int correctY = answer["y"];
        
        // Generate answer options (correct answer + 3 wrong answers)
        // For simplicity, place correct answer at index 0 and generate 3 random wrong answers
        dest[i].correctOption = 0;
        dest[i].options[0].x = correctX;
        dest[i].options[0].y = correctY;
        
        // Generate 3 wrong answers
        for (int j = 1; j < 4; j++) {
            bool unique = false;
            int attempts = 0;
            while (!unique && attempts < 20) {
                int wrongX = random(1, 7);
                int wrongY = random(0, 6);
                
                // Check if unique
                bool found = false;
                for (int k = 0; k < j; k++) {
                    if (dest[i].options[k].x == wrongX && dest[i].options[k].y == wrongY) {
                        found = true;
                        break;
                    }
                }
                
                if (!found) {
                    dest[i].options[j].x = wrongX;
                    dest[i].options[j].y = wrongY;
                    unique = true;
                }
                attempts++;
            }
        }
        
        // Shuffle options
        for (int j = 3; j > 0; j--) {
            int swapIdx = random(0, j + 1);
            auto temp = dest[i].options[j];
            dest[i].options[j] = dest[i].options[swapIdx];
            dest[i].options[swapIdx] = temp;
            
            // Update correct option index
            if (swapIdx == dest[i].correctOption) {
                dest[i].correctOption = j;
            } else if (j == dest[i].correctOption) {
                dest[i].correctOption = swapIdx;
            }
        }
    }
    
    return count;
}

void PuzzleLoader::disconnect() {
    if (wifiConnected) {
        WiFi.disconnect();
        wifiConnected = false;
        Serial.println("WiFi disconnected");
    }
}

#endif // PUZZLE_LOADER_H