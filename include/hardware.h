#ifndef HARDWARE_H
#define HARDWARE_H

#include <Arduino.h>
#include "config.h"

class Hardware {
public:
    static void init();
    
    // Joystick
    static int readJoystickX();
    static int readJoystickY();
    static bool isButtonPressed();
    
    // RGB LED
    static void setRGBColor(int r, int g, int b);
    static void ledOff();
    static void ledGreen();
    static void ledRed();
    static void ledBlue();
    static void ledYellow();
    
    // Timing
    static unsigned long getMillis();
    static void delayMs(unsigned long ms);
    
private:
    static unsigned long lastButtonTime;
};

// Implementation
unsigned long Hardware::lastButtonTime = 0;

void Hardware::init() {
    pinMode(JOY_BTN, INPUT_PULLUP);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_R, OUTPUT);
    pinMode(LED_G, OUTPUT);
    pinMode(LED_B, OUTPUT);
    
    ledOff();
}

int Hardware::readJoystickX() {
    return analogRead(JOY_X);
}

int Hardware::readJoystickY() {
    return analogRead(JOY_Y);
}

bool Hardware::isButtonPressed() {
    if (digitalRead(JOY_BTN) == LOW) {
        if (millis() - lastButtonTime > BUTTON_DELAY) {
            lastButtonTime = millis();
            return true;
        }
    }
    return false;
}

void Hardware::setRGBColor(int r, int g, int b) {
    analogWrite(LED_R, r);
    analogWrite(LED_G, g);
    analogWrite(LED_B, b);
}

void Hardware::ledOff() {
    setRGBColor(0, 0, 0);
}

void Hardware::ledGreen() {
    setRGBColor(0, 255, 0);
}

void Hardware::ledRed() {
    setRGBColor(255, 0, 0);
}

void Hardware::ledBlue() {
    setRGBColor(0, 0, 255);
}

void Hardware::ledYellow() {
    setRGBColor(255, 255, 0);
}

unsigned long Hardware::getMillis() {
    return millis();
}

void Hardware::delayMs(unsigned long ms) {
    delay(ms);
}

#endif // HARDWARE_H
