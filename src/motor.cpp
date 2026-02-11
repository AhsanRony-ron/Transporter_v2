#include <Arduino.h>
#include "Settings.h"
#include "Motor.h"

bool invertMotor[4] = { true, true, false, false }; 

int applyDeadZone(int val){
  return (abs(val) < DEADZONE) ? 0 : val;
}

void controlMecanum(int forward, int strafe, int rotate){
  int vy_in = applyDeadZone(forward);
  int vx_in = applyDeadZone(strafe);
  int w_in  = applyDeadZone(rotate);

  auto norm = [](int v)->float {
    float f = (float)v / 127.0f;     
    if (f > 1.0f) f = 1.0f;
    if (f < -1.0f) f = -1.0f;
    return f;
  };

  float fy = norm(vy_in);
  float fx = norm(vx_in);
  float fw = norm(w_in);

  int vx = (int)roundf(fx * maxspeed);
  int vy = (int)roundf(fy * maxspeed);
  int w  = (int)roundf(fw * maxspeed);

  int mFL =  vx - vy - w;
  int mFR =  vx + vy + w;
  int mRL =  vx + vy - w;
  int mRR =  vx - vy + w;

  int maxCalc = max(
    max(abs(mFL), abs(mFR)),
    max(abs(mRL), abs(mRR))
  );

  if (maxCalc > maxspeed) {
    float scale = (float)maxspeed / (float)maxCalc;
    mFL = (int)roundf(mFL * scale);
    mFR = (int)roundf(mFR * scale);
    mRL = (int)roundf(mRL * scale);
    mRR = (int)roundf(mRR * scale);
  }

  int target[4] = { mFL, mFR, mRL, mRR };

  const int OUT_DEADBAND = 3;
  for (int i = 0; i < 4; i++) {
    if (abs(target[i]) <= OUT_DEADBAND) {
      target[i] = 0;
    }
  }


  int moveMag = abs(vx) + abs(vy) + abs(w);

  unsigned long now = millis();
  unsigned long dt  = now - lastRampMillis;
  lastRampMillis = now;

  float maxStepF = motorCalibration[4] * (float)dt;
  int   maxStep  = (int)roundf(maxStepF);

  for (int i = 0; i < 4; i++) {
    
    int cur = currentPWMval[i];
    int tgt = target[i];

    if (maxStep <= 0) {
      currentPWMval[i] = tgt;
    } else {
    int delta = tgt - cur;

    /* ===== DESER / STOP: LANGSUNG ===== */
    if (abs(tgt) <= abs(cur)) {
      currentPWMval[i] = tgt;
    }
    /* ===== AKSELERASI: RAMP ===== */
    else if (maxStep > 0) {
      if (abs(delta) <= maxStep) {
        currentPWMval[i] = tgt;
      } else {
        currentPWMval[i] = cur + constrain(delta, -maxStep, maxStep);
      }
    }
    /* ===== FALLBACK ===== */
    else {
      currentPWMval[i] = tgt;
    }

    }

    setMotor(i, currentPWMval[i], moveMag);
  }

  // update motor status vars supaya monitoring tetap konsisten
  motorFrontLeft  = currentPWMval[0];
  motorFrontRight = currentPWMval[1];
  motorRearLeft   = currentPWMval[2];
  motorRearRight  = currentPWMval[3];
}

// ======== SETMOTOR: RIGID BRAKE ONLY (SAMA DENGAN SEBELUMNYA) ========
void setMotor(int id, int speed, int moveMag){
  int pin1, pin2, pwm;
  switch(id){
    case 0: pin1 = Am1; pin2 = Am2; pwm = PWMa; break;
    case 1: pin1 = Bm1; pin2 = Bm2; pwm = PWMb; break;
    case 2: pin1 = Cm1; pin2 = Cm2; pwm = PWMc; break;
    case 3: pin1 = Dm1; pin2 = Dm2; pwm = PWMd; break;
    default: return;
  }

  // Terapkan kalibrasi di sini (speed bisa negatif)
  float calibratedF = (float)speed * motorCalibration[id];

  // bulatkan ke int dan batasi ke rentang -255..255
  int out = (int)roundf(calibratedF);
  out = constrain(out, -255, 255);

  if (invertMotor[id]) out = -out;

  if (out != 0){
    if (out > 0){
      digitalWrite(pin1, HIGH); digitalWrite(pin2, LOW);
    } else {
      digitalWrite(pin1, LOW); digitalWrite(pin2, HIGH);
    }
    int pwmVal = constrain(abs(out), 0, 255);
    // gunakan ledcWrite untuk ESP32 (pastikan channel sudah disetup di setup())
    ledcWrite(pwm, pwmVal);
    return;
  }

  // out == 0 -> RIGID BRAKE: short-brake dengan level tetap (MIN_BRAKE_PWM)
  if (speedCalibrations[3] == 1) {
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, LOW);
    ledcWrite(pwm, 0);
    return;
  }
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  ledcWrite(pwm, MIN_BRAKE_PWM);
}

// ======== PRESET HELPERS ========
void forward(int s){ controlMecanum(s, 0, 0); }
void backward(int s){ controlMecanum(-s, 0, 0); }
void strafeRight(int s){ controlMecanum(0, s, 0); }
void strafeLeft(int s){ controlMecanum(0, -s, 0); }
void rotateCW(int s){ controlMecanum(0, 0, s); }
void rotateCCW(int s){ controlMecanum(0, 0, -s); }