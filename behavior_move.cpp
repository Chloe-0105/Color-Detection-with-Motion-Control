/**
 * @file behavior_move.cpp
 * @brief Forward distance behavior (encoder-counted).
 */
#include "behavior.h"
#include "behavior_internal.h"
#include "sensors.h"
#include "config_pins.h"
#include "motor.h"
#include "oled.h"



enum ColorTurnSubState {
    COLOR_TURN_INIT,
    COLOR_TURN_DETECT,
    COLOR_FORWARD,
    COLOR_TURN_ACTION,
    COLOR_TURN_DELAY,
    COLOR_TURN_DONE
};

static float targetDistanceCM = 0;
static long targetEncoderTicks = 0;

static ColorTurnSubState currentColorTurnSubState = COLOR_TURN_INIT;
static int detectedColor = 0;      // 0=unknown, 1=green, 2=red
static int lastDetectedColor = 0;  // 0=unknown, 1=green, 2=red
static long turnStartTicks = 0;
static unsigned long turnStartTime = 0;
static unsigned long lastActionTime = 0;

void startDetectColorAndTurn() {
    currentRobotState = DETECTING_COLOR;
    currentColorTurnSubState = COLOR_TURN_INIT;
    lastActionTime = millis();
    detectedColor = 0;
    lastDetectedColor = 0;
    oledShowText("Detecting Color", "...");
}

int getLastDetectedColor() {
    return lastDetectedColor;
}

void updateDetectingColor() {
    const unsigned long currentMillis = millis();

    switch (currentColorTurnSubState) {
        case COLOR_TURN_INIT:
            stopRobot();
            Serial.println("Starting color detection...");
            currentColorTurnSubState = COLOR_TURN_DETECT;
            lastActionTime = currentMillis;
            break;


        case COLOR_TURN_DETECT:
            if (currentMillis - lastActionTime >= 100) {
                detectedColor = detectFloorColor();
                if (detectedColor != 0) {
                    lastDetectedColor = detectedColor;
                    currentColorTurnSubState = COLOR_TURN_ACTION;
                    lastActionTime = currentMillis;
                } else {
                    Serial.println("No color");
                    currentColorTurnSubState = COLOR_TURN_DONE;
                    lastActionTime = currentMillis;
                }
            }
            break;

        case COLOR_TURN_ACTION:
            resetEncoderCounts();
            turnStartTicks = getAverageAbsoluteEncoderCount();
            turnStartTime = currentMillis;

            if (detectedColor == 1) {
                stopRobot();
                Serial.println("Green detected, counterclockwise"); 
                resetEncoderCounts();
                turnStartTicks = getAverageAbsoluteEncoderCount();
                turnStartTime = currentMillis;
                currentColorTurnSubState = COLOR_TURN_DELAY;
            } 
            if (detectedColor == 2) {
                stopRobot();
                Serial.println("Red detected, Clockwise"); 
                resetEncoderCounts();
                turnStartTicks = getAverageAbsoluteEncoderCount();
                turnStartTime = currentMillis;
                currentColorTurnSubState = COLOR_TURN_DELAY;    
            } 
            if (detectedColor == 3) {
                Serial.println("Black detected, Forward");
                oledShowText("Black");
                resetEncoderCounts();
                currentColorTurnSubState = COLOR_FORWARD;
            }
            if (detectedColor == 0) {
                Serial.println("No color detected");
                oledShowText("No color");
                currentColorTurnSubState = COLOR_TURN_DONE;
            }
            break;
            

        case COLOR_FORWARD: {
            float distanceCM;
            targetDistanceCM = distanceCM;
            targetEncoderTicks = static_cast<long>(distanceCM * TICKS_PER_CM);

            resetEncoderCounts();
            moveRobot(moveForward, MAIN_SPEED);
            currentRobotState = MOVING_FORWARD_DISTANCE;

            Serial.print("Starting move forward: ");
            Serial.print(distanceCM);
            Serial.println(" cm");
            oledShowText("Moving " + String(distanceCM) + "cm", "Enc: 0/" + String(targetEncoderTicks));
            currentColorTurnSubState = COLOR_TURN_DONE;
        }

        case COLOR_TURN_DELAY: {
            const long currentTicks = getAverageAbsoluteEncoderCount();

            if (currentTicks - turnStartTicks >= TURN_90_DEGREE_ENCODER_TICKS) {
                stopRobot();
                delay(100);
                resetEncoderCounts();
                Serial.println("Encoder-based 90 degree turn complete.");
                currentColorTurnSubState = COLOR_TURN_DONE;
            } 
            if (currentMillis - turnStartTime >= TURN_90_TIMEOUT_MS) {
                stopRobot();
                delay(100);
                resetEncoderCounts();
                Serial.println("Turn timeout reached.");
                currentColorTurnSubState = COLOR_TURN_DONE;
            }
            break;
        }

        case COLOR_TURN_DONE:
            currentRobotState = BEHAVIOR_COMPLETE;
            Serial.println("Color detection and turn behavior complete.");
            oledShowText("Turn Complete!", "Next Step...");
            break;
    }
}

void startMoveForwardDistanceCM(float distanceCM) {
    targetDistanceCM = distanceCM;
    targetEncoderTicks = static_cast<long>(distanceCM * TICKS_PER_CM);

    resetEncoderCounts();
    moveRobot(moveForward, MAIN_SPEED);
    currentRobotState = MOVING_FORWARD_DISTANCE;

    Serial.print("Starting move forward: ");
    Serial.print(distanceCM);
    Serial.println(" cm");
    oledShowText("Moving " + String(distanceCM) + "cm", "Enc: 0/" + String(targetEncoderTicks));
}             

void updateMovingForwardDistance() {
    oledShowText("Moving " + String(targetDistanceCM) + "cm",
                 "Enc: " + String(getAverageEncoderCount()) + "/" + String(targetEncoderTicks));

    if (getAverageEncoderCount() >= targetEncoderTicks) {
        stopRobot();
        currentRobotState = BEHAVIOR_COMPLETE;
        Serial.println("Move forward complete.");
        oledShowText("Moved " + String(targetDistanceCM) + "cm", "Done.");
    }
}

void updateRotatingClockwise() {
    const long currentTicks = getAverageAbsoluteEncoderCount();
    oledShowText("Rotating Clockwise");
    if (currentTicks - turnStartTicks >= TURN_90_DEGREE_ENCODER_TICKS) {
        oledShowText("Turn Complete!", "Next Step...");
        currentRobotState = BEHAVIOR_COMPLETE;
        stopRobot();
        delay(100);
        resetEncoderCounts();
        Serial.println("Encoder-based 90 degree turn complete.");
    }
}


/**change if needed
void startRotateClockwise() {
    resetEncoderCounts();
    turnStartTicks = getAverageAbsoluteEncoderCount();
    turnStartTime = currentMillis;
    Serial.println("turning RIGHT (Clockwise)");
    currentRobotState = ROTATING_CLOCKWISE;
    moveRobot(moveClockwise, TURN_SPEED);
}
**/

/**
void updateMovingForwardDistance() {
    oledShowText("Moving " + String(targetDistanceCM) + "cm",
                 "Enc: " + String(getAverageEncoderCount()) + "/" + String(targetEncoderTicks));

    if (getAverageEncoderCount() >= targetEncoderTicks) {
        stopRobot();
        currentRobotState = BEHAVIOR_COMPLETE;
        Serial.println("Move forward complete.");
        oledShowText("Moved " + String(targetDistanceCM) + "cm", "Done.");
    }
}
**/

/**change if needed
void updateRotatingClockwise() {
    const long currentTicks = getAverageAbsoluteEncoderCount();
    oledShowText("Rotating Clockwise");
    if (currentTicks - turnStartTicks >= TURN_90_DEGREE_ENCODER_TICKS) {
        oledShowText("Turn Complete!", "Next Step...");
        currentRobotState = BEHAVIOR_COMPLETE;
        stopRobot();
        //delay(200);
        resetEncoderCounts();
        Serial.println("Encoder-based 90 degree turn complete.");
    }
}
**/