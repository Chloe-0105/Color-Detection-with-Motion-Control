/**
 * @file config_pins.h
 * @brief Hardware pin assignments and tunable constants for the ELEC3848 robot.
 *
 * All Arduino Mega pin numbers and mission-level timing/distance parameters are
 * centralised here so they can be adjusted in one place without touching other
 * source files. Constants that are likely to need physical tuning are marked
 * with a "tune:" note in their comment.
 */
#pragma once

#define CONFIG_H
#define CONFIG_H

const unsigned long SERIAL_BAUD = 115200;

const unsigned long SENSOR_PERIOD_MS = 20;
const unsigned long MOTOR_PERIOD_MS = 100;
const unsigned long WATCHDOG_TIMEOUT_MS = 500;

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Movement tuning
const int MAIN_SPEED = 60;
const int TURN_SPEED = 35;
const int STRAFE_SPEED = 50;
const int MOTOR_SYNC_DELAY = 50; // Delay before motor sync starts adjusting PWM

const float TICKS_PER_CM = 18.0;   // tune: Number of encoder ticks for 1 cm of wheel travel
const float CM_PER_TICK = 1.0 / TICKS_PER_CM;
const int WALL_EQUAL_TOLERANCE_CM = 1;
const int MOVE_FORWARD_DISTANCE_CM = 5; //changed length 5cm starting

const int COLOR_READ_DELAY_MS = 50;   // for sensors.cpp color sensor settling

const int TURN_90_DEGREE_ENCODER_TICKS = 550;
const int TURN_90_TIMEOUT_MS = 3000;

// Post-turn alignment targets
//const int POST_TURN_FRONT_TARGET_CM = 15;
//const int POST_TURN_SIDE_TARGET_CM  = 21;

// Post-turn front distance adjustment
//const int POST_TURN_FRONT_MOVE_DURATION_MS = 120;

// Skip-to-color protection when ultrasonic keeps failing
//const int ULTRASONIC_999_THRESHOLD = 8;          // how many bad readings in a row
//const int ULTRASONIC_999_TIMEOUT_MS = 1200;      // or how long it stays bad

// Constants for enhanced wall alignment
//const int ALIGNMENT_CONFIRMATION_THRESHOLD = 3;
//const int TARGET_WALL_DISTANCE_CM = 21;
//const int DISTANCE_TOLERANCE_CM = 1;
//const int ALIGN_TURN_DURATION_MS = 130; // Duration for small corrective turns during alignment

// Constants for side wall alignment
//const int TARGET_SIDE_WALL_DISTANCE_CM = 63;
//const int SIDE_ALIGN_MOVE_DURATION_MS = 150; // Duration for small strafing movements

// Wheels
#define FRONT_RIGHT_PWM 12
#define FRONT_RIGHT_BACKWARD 34
#define FRONT_RIGHT_FORWARD 35
#define FRONT_RIGHT_EN_A 18
#define FRONT_RIGHT_EN_B 31

#define FRONT_LEFT_PWM 8
#define FRONT_LEFT_BACKWARD 36
#define FRONT_LEFT_FORWARD 37
#define FRONT_LEFT_EN_A 19
#define FRONT_LEFT_EN_B 38

#define BACK_RIGHT_PWM 9
#define BACK_RIGHT_BACKWARD 43
#define BACK_RIGHT_FORWARD 42
#define BACK_RIGHT_EN_A 3
#define BACK_RIGHT_EN_B 49

#define BACK_LEFT_PWM 5
#define BACK_LEFT_BACKWARD A5
#define BACK_LEFT_FORWARD A4
#define BACK_LEFT_EN_A 2
#define BACK_LEFT_EN_B A1

#define SERVO_1_PIN 44
#define SERVO_2_PIN 45
#define SERVO_3_PIN 46
#define SERVO_4_PIN 13

#define SERVO_CENTER_ANGLE 90
#define SERVO_CW_ANGLE 180
#define SERVO_CCW_ANGLE 0

// Front Ultrasonic Sensors
#define LEFT_US_TRIG A9
#define LEFT_US_ECHO A8
#define RIGHT_US_TRIG A11
#define RIGHT_US_ECHO A10

// Right-facing Ultrasonic Sensor
#define RIGHT_US_TRIG_SIDE A6
#define RIGHT_US_ECHO_SIDE A0

//Left-facing Ultrasonic Sensor
#define LEFT_US_TRIG_SIDE 24
#define LEFT_US_ECHO_SIDE 22

#define US_FL 0 // FL - Front Left
#define US_FR 1 // FR - Front Right
#define US_SL 2 // SL - Side Left
#define US_SR 3 // SR - Side Right

// TCS3200 Color Sensor
#define COLOR_S0 A12
#define COLOR_S1 A13
#define COLOR_S2 A14
#define COLOR_S3 A15
#define COLOR_OUT A7

// Movement IDs
#define moveForward 0
#define moveBackward 1
#define moveLeft 2
#define moveRight 3
#define moveClockwise 4
#define moveCounterclockwise 5