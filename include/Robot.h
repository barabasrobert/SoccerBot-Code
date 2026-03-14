#pragma once
#include <Servo.h>
#include <Arduino.h>

// Robot.h header file
// Contains the servo objects and functions for moving them.

extern Servo hipL;
extern Servo hipR;
extern Servo footL;
extern Servo footR;

// Initialize the servos and set them to their starting positions
void start();

// Perform a forward walking step
void walkStep();

// Make the robot turn left/right with a turn angle
void turnLeft(int);
void turnRight(int);
