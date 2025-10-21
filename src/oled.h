#ifndef OLED_H
#define OLED_H

#include <Arduino.h>

// ===== DISPLAY FUNCTIONS =====
void mainDisplay();
void idleDisplay();
void nameDisplay();
void AccelSetting();
void drawMotorBar(int x, int y, int value, int maxVal, const char* label);
void CalibrationSetting();

#endif