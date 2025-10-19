#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

// ===== MOTOR CONTROL FUNCTIONS =====
void controlMecanum(int forward, int strafe, int rotate);
void setMotor(int id, int speed, int moveMag, bool isRotating = false);
int applyDeadZone(int val);

// Preset movement functions
void forward(int s);
void backward(int s);
void strafeRight(int s);
void strafeLeft(int s);
void rotateCW(int s);
void rotateCCW(int s);

#endif