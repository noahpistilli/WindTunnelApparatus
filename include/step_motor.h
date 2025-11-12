#pragma once

#include <Arduino.h>

class StepMotor {
public:
    StepMotor() {
        pinMode(DIR_PIN, OUTPUT);
        pinMode(STEP_PIN, OUTPUT);
        // Default to clockwise, can change.
        digitalWrite(DIR_PIN, HIGH);
    }

    void rotate(int degrees) const {
        int dir = LOW;
        if (degrees < 0) {
            dir = HIGH;
        }

        const long steps = abs(50*degrees);

        digitalWrite(DIR_PIN, dir);
        for (long i = 0; i < steps; i++) {
            digitalWrite(STEP_PIN, HIGH);
            delayMicroseconds(STEP_SPEED);
            digitalWrite(STEP_PIN, LOW);
            delayMicroseconds(STEP_SPEED);
        }
    }

private:
    static constexpr int DIR_PIN = 2;
    static constexpr int STEP_PIN = 3;
    static constexpr float STEP_ANGLE = 1.8;
    static constexpr float STEP_SPEED = 800;
};