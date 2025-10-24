#include <Arduino.h>
#include <U8g2lib.h>
#include "Settings.h"
#include "oled.h"
#include "gif.h"
#include <Wire.h>
#include <Ps3Controller.h>


void drawMotorBar(int x, int y, int value, int maxVal, const char* label) {

  int barWidth = map(abs(value), 0, maxVal, 0, 40);
  u8g2.setFont(u8g2_font_new3x9pixelfont_tr);
  u8g2.drawStr(x, y, label);

  u8g2.drawFrame(x + 15, y - 6, 42, 8);

  if (value > 0) {
    u8g2.drawBox(x + 16, y - 5, barWidth, 6);
  } else if (value < 0) {
    u8g2.drawBox(x + 56 - barWidth, y - 5, barWidth, 6);
  }

  u8g2.setCursor(x + 60, y);
  u8g2.print(value);
}

void mainDisplay() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
 
  u8g2.setFont(u8g2_font_new3x9pixelfont_tr);

  if (displayPage == 0) {
	u8g2.setFont(u8g2_font_new3x9pixelfont_tr);
	u8g2.drawStr(0, 12, Ps3.isConnected() ? "Connect" : "Disconnect");
	u8g2.drawStr(0, 24, capiton ? "Grp" : "Ungrip");
	u8g2.setCursor(0, 36);
	u8g2.print(map(G1, 145, 0, 0, 90));
	u8g2.drawStr(0, 48, STBYStatus ? "STBY on" : "STBY off");

	float v = getBatteryVoltage();
	char buf[10];
	snprintf(buf, sizeof(buf), "%.2fV", v);
	u8g2.drawStr(0, 60, buf);
  } else if (displayPage == 1) {
	u8g2.setCursor(6, 16);
	u8g2.print("A: ");
	u8g2.print(motorCalibration[0], 2);
	u8g2.setCursor(6, 28);
	u8g2.print("B: ");
	u8g2.print(motorCalibration[1], 2);
	u8g2.setCursor(6, 40);
	u8g2.print("C: ");
	u8g2.print(motorCalibration[2], 2);
	u8g2.setCursor(6, 52);
	u8g2.print("D: ");
	u8g2.print(motorCalibration[3], 2);
	u8g2.setCursor(6, 64);
	u8g2.print("E: ");
	u8g2.print(motorCalibration[4], 2);

	CalibrationSetting();
  }

  drawMotorBar(50, 20, motorFrontLeft , 255, "FL");
  drawMotorBar(50, 32, motorFrontRight, 255, "FR");
  drawMotorBar(50, 44, motorRearLeft  , 255, "RL");
  drawMotorBar(50, 56, motorRearRight , 255, "RR");



  u8g2.sendBuffer();
}

void idleDisplay() {
	static uint8_t idx = 0;
  static unsigned long lastMillis = 0;

  unsigned long now = millis();
  if (now - lastMillis >= 100) { // aman terhadap overflow millis()
    lastMillis = now;

    u8g2.clearBuffer();
    u8g2.drawXBMP(0, 0, 128, 64, frames[idx]);
    u8g2.sendBuffer();

    idx++;
    if (idx >= 10) idx = 0;
  }
} 

void nameDisplay() {
  u8g2.clearBuffer();
  u8g2.setDrawColor(1);
  u8g2.setFont(u8g2_font_logisoso18_tr);
  u8g2.drawStr(0, 48, "Narukami");

  u8g2.sendBuffer();
}

// void AccelSetting() {
//   if (Up) {
//     if (valpos == 1) {accelPerMs += 1;}
//     if (valpos == 2) {accelPerMs += 0.1;}
//     if (valpos == 3) {accelPerMs += 0.01;}
//     delay(200);
//   }
//     if (Down) {
//     if (valpos == 1) {accelPerMs -= 1;}
//     if (valpos == 2) {accelPerMs -= 0.1;}
//     if (valpos == 3) {accelPerMs -= 0.01;}
//     delay(200);
//   }

//   if (Right&& valpos < 3) {valpos +=1; delay(200);}
//   if (Left && valpos > 1) {valpos -=1; delay(200);}

//   u8g2.clearBuffer();
//   u8g2.setDrawColor(1);
//   u8g2.setFont(u8g2_font_logisoso18_tr);
//   u8g2.setCursor(0, 32);
//   u8g2.print(accelPerMs);
//   u8g2.setCursor(0, 64);
//   u8g2.print(valpos);

//   u8g2.sendBuffer();
// }

void CalibrationSetting() {
  int Cursor[5] = {16, 28, 40, 52, 64};
	
  if (Up) {
    if (valpos == 1) {motorCalibration[i] += 1;}
    if (valpos == 2) {motorCalibration[i] += 0.1;}
    if (valpos == 3) {motorCalibration[i] += 0.01;}
    delay(200);
  }
    if (Down) {
    if (valpos == 1) {motorCalibration[i] -= 1;}
    if (valpos == 2) {motorCalibration[i] -= 0.1;}
    if (valpos == 3) {motorCalibration[i] -= 0.01;}
    delay(200);
  }

  if (Right) {valpos +=1; if (valpos > 3) {valpos = 1;} delay(200);}
  if (Left) {valpos -=1; if (valpos < 1) {valpos = 3;} delay(200);}

  u8g2.setCursor(0, Cursor[i]);
  u8g2.print(">");
  u8g2.setCursor(40, 64);
  u8g2.print(valpos);

  if (Cross) {i +=1; if (i > 4) {i = 0;} delay(200);}
  if (Triagnle) {i -=1; if (i < 0) {i = 4;} delay(200);}
  if (Circle) {saveCalibration(); delay(100);}
}