/**
 * @file sensors.cpp
 * @brief Sensor driver implementation.
 *
 * Implements HC-SR04 ultrasonic ranging, analogue light-intensity reading with
 * optional two-point calibration, and TCS3200 RGB colour detection for
 * green/red floor tile identification.
 */


#include "sensors.h"
#include "config_pins.h"
#include <Arduino.h>
#include "oled.h"

int Red = 0, Blue = 0, Green = 0;

void setupSensors() {
	pinMode(LEFT_US_TRIG, OUTPUT);
	pinMode(LEFT_US_ECHO, INPUT);

	pinMode(RIGHT_US_TRIG, OUTPUT);
	pinMode(RIGHT_US_ECHO, INPUT);

    pinMode(RIGHT_US_TRIG_SIDE, OUTPUT);
    pinMode(RIGHT_US_ECHO_SIDE, INPUT);

    pinMode(LEFT_US_TRIG_SIDE, OUTPUT);
    pinMode(LEFT_US_ECHO_SIDE, INPUT);

    pinMode(COLOR_S0, OUTPUT);
    pinMode(COLOR_S1, OUTPUT);
    pinMode(COLOR_S2, OUTPUT);
    pinMode(COLOR_S3, OUTPUT);
    pinMode(COLOR_OUT, INPUT);

    // TCS3200 frequency scaling = 100% (changed COLOR_S1 HIGH)
    digitalWrite(COLOR_S0, HIGH);
    digitalWrite(COLOR_S1, HIGH);

	Serial.println("Sensors setup complete.");
}


int getUltrasonicCM(UltrasonicSensorID sensor_id) {
	int trigPin = 0;
	int echoPin = 0;

	// Select the correct pins based on sensor index
	switch (sensor_id) {
        case US_FRONT_LEFT:
            trigPin = LEFT_US_TRIG;
            echoPin = LEFT_US_ECHO;
            break;
        case US_FRONT_RIGHT:
            trigPin = RIGHT_US_TRIG;
            echoPin = RIGHT_US_ECHO;
            break;
        case US_SIDE_RIGHT:
            trigPin = RIGHT_US_TRIG_SIDE;
            echoPin = RIGHT_US_ECHO_SIDE;
            break;
        case US_SIDE_LEFT:
            trigPin = LEFT_US_TRIG_SIDE;
            echoPin = LEFT_US_ECHO_SIDE;
            break;
        default:
            // Handle invalid sensor index, return a large value to indicate error
            return 999;
    }

	digitalWrite(trigPin, LOW);
	delayMicroseconds(2);
	digitalWrite(trigPin, HIGH);
	delayMicroseconds(10);
	digitalWrite(trigPin, LOW);

	long duration = pulseIn(echoPin, HIGH, 30000); // Timeout after 30ms (max distance ~5m)
	int cm = (duration / 2) / 29.1;

    // Filter out unrealistic readings
	if (cm <= 0 || cm > 250) {
		cm = 999; // Indicate out of range or error
	}
	return cm;
}

// Helper function to read raw RGB values (period of frequency, lower is more intense)
void readRGB(int &r, int &g, int &b) {
    // Read Red
    digitalWrite(COLOR_S2, LOW);
    digitalWrite(COLOR_S3, LOW);
    delay(COLOR_READ_DELAY_MS); // Allow sensor to stabilize
    r = pulseIn(COLOR_OUT, LOW); 

    // Read Green
    digitalWrite(COLOR_S2, HIGH);
    digitalWrite(COLOR_S3, HIGH);
    delay(COLOR_READ_DELAY_MS);
    g = pulseIn(COLOR_OUT, HIGH);

    // Read Blue
    digitalWrite(COLOR_S2, LOW);
    digitalWrite(COLOR_S3, HIGH);
    delay(COLOR_READ_DELAY_MS);
    b = pulseIn(COLOR_OUT, LOW);
}


//void readRGBAverage() {
int detectFloorColor() {
    int r, g, b;
    readRGBAverage(r, g, b);

    float r_int = (r > 0) ? (10000.0 / r) : 0;
    float g_int = (g > 0) ? (10000.0 / g) : 0;
    float b_int = (b > 0) ? (10000.0 / b) : 0;
    float total = r_int + g_int + b_int;


    if (g_int > 1 && g_int < 10 && r_int > 2 && r_int < 10 && b_int > 1 && b_int < 5) {
        Serial.println(g_int);
        Serial.println(r_int);
        Serial.println(b_int);
        Serial.println("GREEN detected");
        return 1;
    }

    else if (r_int > 2 && r_int < 29 && g_int > 1 && g_int < 6 && b_int > 1 && b_int < 6) {
        Serial.println(g_int);
        Serial.println(r_int);
        Serial.println(b_int);
        Serial.println("RED detected");
        return 2;
    }
    
    else if(r_int < 3 && g_int < 1 && b_int < 1) {
        Serial.println(g_int);
        Serial.println(r_int);
        Serial.println(b_int);
        Serial.println("Black");
        return 3;
    }

    else {
        Serial.println(g_int);
        Serial.println(r_int);
        Serial.println(b_int);
        Serial.println("Nothing");
        return 0;
    }
        
}

    // ALWAYS return 0 if nothing is found to prevent freezing
   // return 0; 



void readRGBAverage(int &r, int &g, int &b) {

    int r1, g1, b1;
    int r2, g2, b2;
    int r3, g3, b3;

  readRGB(r1, g1, b1);
  delay(30);
  readRGB(r2, g2, b2);
  delay(30);
  readRGB(r3, g3, b3);

  r = (r1 + r2 + r3) / 3;
  g = (g1 + g2 + g3) / 3;
  b = (b1 + b2 + b3) / 3;
}



    // ALWAYS return 0 if nothing is found to prevent freezing
    //return 0; 
