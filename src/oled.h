#ifndef OLED_H
#define OLED_H

#include <Arduino.h>

// ===== DISPLAY FUNCTIONS =====
void display();
void mainDisplay();
void D1();
void D2();
void D3();
void D4();
void idleDisplay();
void nameDisplay();
void AccelSetting();
void drawMotorBar(int x, int y, int value, int maxVal, const char* label);
void CalibrationSetting();
void ServoSetting();
void SpeedSetting();
#endif