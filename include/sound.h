#ifndef SOUND_H
#define SOUND_H

#include <Arduino.h>
#include "config.h"

class Sound {
public:
    static void playBeep(int frequency, int duration);
    static void playStartup();
    static void playStartGame();
    static void playCorrect();
    static void playWrong();
    static void playGameOver();
    static void playNewHighScore();
    static void playNavigation();
    static void playSelect();
    static void playWarning();
    
private:
    static void playMelody(const int* notes, const int* durations, int length);
};

void Sound::playBeep(int frequency, int duration) {
    tone(BUZZER_PIN, frequency, duration);
    delay(duration);
    noTone(BUZZER_PIN);
}

void Sound::playNavigation() {
    playBeep(NOTE_C4, 30);
}

void Sound::playSelect() {
    playBeep(NOTE_E4, 100);
}

void Sound::playWarning() {
    playBeep(NOTE_A4, 100);
}

void Sound::playStartup() {
    int melody[] = {NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5};
    for (int i = 0; i < 4; i++) {
        tone(BUZZER_PIN, melody[i], 100);
        delay(120);
    }
    noTone(BUZZER_PIN);
}

void Sound::playStartGame() {
    int melody[] = {NOTE_G4, NOTE_C5, NOTE_E4};
    for (int i = 0; i < 3; i++) {
        tone(BUZZER_PIN, melody[i], 150);
        delay(170);
    }
    noTone(BUZZER_PIN);
}

void Sound::playCorrect() {
    int melody[] = {NOTE_C5, NOTE_E4, NOTE_G4};
    for (int i = 0; i < 3; i++) {
        tone(BUZZER_PIN, melody[i], 100);
        delay(110);
    }
    noTone(BUZZER_PIN);
}

void Sound::playWrong() {
    tone(BUZZER_PIN, 200, 100);
    delay(120);
    tone(BUZZER_PIN, 150, 200);
    delay(220);
    noTone(BUZZER_PIN);
}

void Sound::playGameOver() {
    int melody[] = {NOTE_E4, NOTE_D4, NOTE_C4};
    for (int i = 0; i < 3; i++) {
        tone(BUZZER_PIN, melody[i], 200);
        delay(220);
    }
    noTone(BUZZER_PIN);
}

void Sound::playNewHighScore() {
    int melody[] = {NOTE_C5, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_B4, NOTE_C5};
    for (int i = 0; i < 8; i++) {
        tone(BUZZER_PIN, melody[i], 80);
        delay(90);
    }
    noTone(BUZZER_PIN);
}

#endif // SOUND_H
