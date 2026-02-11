#include <Arduino.h>
#include <U8g2lib.h>
#include "Settings.h"
#include "oled.h"
#include "gif.h"
#include <Wire.h>
#include <Ps3Controller.h>

void display() {
  if (Select) {displayPage += 1; if (displayPage == 5) {displayPage = 0;} delay(200);}            // Display Page

  u8g2.clearBuffer();
  if (displayPage == 0) {mainDisplay(); D1();}
  else if (displayPage == 1) {mainDisplay(); D2();}
  else if (displayPage == 2) {mainDisplay(); D3();}
  else if (displayPage == 3) {mainDisplay(); D4();}
  else {nameDisplay();} 

  u8g2.sendBuffer();
}

void mainDisplay() {
  u8g2.setDrawColor(1);
 
  u8g2.setFont(u8g2_font_new3x9pixelfont_tr);

  drawMotorBar(50, 20, motorFrontLeft , 255, "FL");
  drawMotorBar(50, 32, motorFrontRight, 255, "FR");
  drawMotorBar(50, 44, motorRearLeft  , 255, "RL");
  drawMotorBar(50, 56, motorRearRight , 255, "RR");
}

void D1() {
  u8g2.setFont(u8g2_font_new3x9pixelfont_tr);
	u8g2.drawStr(0, 12, Ps3.isConnected() ? "Connect" : "Disconnect");
  u8g2.setCursor(0, 24);
  u8g2.print("G2: ");
	u8g2.print(G2);
	u8g2.setCursor(0, 36);
  u8g2.print("G1: ");
	u8g2.print(G1);
	u8g2.drawStr(0, 48, STBYStatus ? "STBY on" : "STBY off");

	float v = getBatteryVoltage();
	char buf[10];
	snprintf(buf, sizeof(buf), "%.2fV", v);
	u8g2.drawStr(0, 60, buf);
}

void D2() {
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

void D3() {
  u8g2.setCursor(6, 16);
	u8g2.print("A: ");
	u8g2.print(servoCalibration[0]);
	u8g2.setCursor(6, 28);
	u8g2.print("B: ");
	u8g2.print(servoCalibration[1]);
	u8g2.setCursor(6, 40);
	u8g2.print("C: ");
	u8g2.print(servoCalibration[2]);
	u8g2.setCursor(6, 52);
	u8g2.print("D: ");
	u8g2.print(servoCalibration[3]);
	u8g2.setCursor(6, 64);
	u8g2.print("E: ");
	u8g2.print(servoCalibration[4]);

	ServoSetting();
}

void D4() {
  u8g2.setCursor(6, 16);
	u8g2.print("A: ");
	u8g2.print(speedCalibrations[0]);
	u8g2.setCursor(6, 28);
	u8g2.print("B: ");
	u8g2.print(speedCalibrations[1]);
	u8g2.setCursor(6, 40);
	u8g2.print("C: ");
	u8g2.print(speedCalibrations[2]);
	u8g2.setCursor(6, 52);
	u8g2.print("D: ");
	u8g2.print(speedCalibrations[3]);
	// u8g2.setCursor(6, 64);
	// u8g2.print("E: ");
	// u8g2.print(speedCalibrations[4]);
	SpeedSetting();
}
// void idleDisplay() {
// 	static uint8_t idx = 0;
//   static unsigned long lastMillis = 0;

//   unsigned long now = millis();
//   if (now - lastMillis >= 100) { // aman terhadap overflow millis()
//     lastMillis = now;

//     u8g2.drawXBMP(0, 0, 128, 64, frames[idx]);

//     idx++;
//     if (idx >= 10) idx = 0;
//   }
// }

void nameDisplay() {
  u8g2.drawXBMP(0, 0, 128, 64, epd_bitmap_Unnes_black);
}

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
  if (L3) {saveCalibration(); delay(100);}
}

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

void ServoSetting() {
  int Cursor[5] = {16, 28, 40, 52, 64};
	
  if (Up) {
    if (valpos == 1) {servoCalibration[i] += 100;}
    if (valpos == 2) {servoCalibration[i] += 10;}
    if (valpos == 3) {servoCalibration[i] += 1;}
    delay(200);
  }
    if (Down) {
    if (valpos == 1) {servoCalibration[i] -= 100;}
    if (valpos == 2) {servoCalibration[i] -= 10;}
    if (valpos == 3) {servoCalibration[i] -= 1;}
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
  if (L3) {saveCalibration(); delay(100);}
}

void SpeedSetting() {
    int Cursor[4] = {16, 28, 40, 52};
	
  if (Up) {
    if (valpos == 1) {speedCalibrations[i] += 100;}
    if (valpos == 2) {speedCalibrations[i] += 10;}
    if (valpos == 3) {speedCalibrations[i] += 1;}
    delay(200);
  }
    if (Down) {
    if (valpos == 1) {speedCalibrations[i] -= 100;}
    if (valpos == 2) {speedCalibrations[i] -= 10;}
    if (valpos == 3) {speedCalibrations[i] -= 1;}
    delay(200);
  }

  if (Right) {valpos +=1; if (valpos > 3) {valpos = 1;} delay(200);}
  if (Left) {valpos -=1; if (valpos < 1) {valpos = 3;} delay(200);}

  u8g2.setCursor(0, Cursor[i]);
  u8g2.print(">");
  u8g2.setCursor(40, 64);
  u8g2.print(valpos);

  if (Cross) {i +=1; if (i > 3) {i = 0;} delay(200);}
  if (Triagnle) {i -=1; if (i < 0) {i = 3;} delay(200);}
  if (L3) {saveCalibration(); delay(100);}
}