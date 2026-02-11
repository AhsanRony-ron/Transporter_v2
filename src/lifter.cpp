#include <Arduino.h>
#include <ESP32Servo.h>
#include "Settings.h"
#include "lifter.h"

void griper() {
  if (capiton == 0) {G2 = servoCalibration[0];}
  else if (capiton == 1){G2 = servoCalibration[1];}
  else {G2 = servoCalibration[2];}

  if (rotate) {G1 = servoCalibration[3];} else {G1 = servoCalibration[4];}

  if (R1 && R2) {ledcWrite(PWMe, 0); ledcWrite(PWMf, 0);}
  else if (R2) {ledcWrite(PWMe, 255); ledcWrite(PWMf, 0); Serial.println("lift");}
  else if (R1) {ledcWrite(PWMe, 0); ledcWrite(PWMf, 255); Serial.println("down");}
  else {ledcWrite(PWMe, 0); ledcWrite(PWMf, 0);}

  servoangkat.write(G1); 
  servocapit.write(G2);
}

void rotation(){
  unsigned long now = millis();
  if (now - timeB < 500) return; // cegah double trigger
  timeB = now;
  rotate = !rotate;

  Serial.println("capit");
  capiton = 0;
}

void capit(){
  unsigned long now = millis();
  if (now - timeA < 500) return; // cegah double trigger
  timeA = now;

  if (!rotate){
      if (capiton == 0 || capiton == 2) {
      capiton = 1;
    } else {
      capiton = 0;
    }
  } else {
    if (capiton == 1 || capiton == 0) {
      capiton = 2;
    } else {
      capiton = 0;
    }
  }
  Serial.println(capiton);
}

// void capit2(){
//   unsigned long now = millis();
//   if (now - timeD < 500) return; // cegah double trigger
//   timeD = now;

//   if (capiton == 1 || capiton == 0) {
//     capiton = 2;
//   } else {
//     capiton = 0;
//   }

//   Serial.println(capiton);
// }