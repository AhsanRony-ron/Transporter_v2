#include <Arduino.h>

#include "Settings.h"
#include "oled.h"
#include "motor.h"

/*-------Model Griper-------*/ 
// #include "servo.h"
#include "lifter.h"

void onConnect() {
  Serial.println("Connected.");
  STBYStatus = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(PinPWMe, OUTPUT);
  pinMode(PinPWMf, OUTPUT);
  digitalWrite(PinPWMe, LOW);
  digitalWrite(PinPWMf, LOW);
  
  prefs.begin("robot", false); // buka namespace
  loadCalibration();
  
  Wire.begin(); 
  Wire.setClock(800000);
  Ps3.attachOnConnect(onConnect);
  Ps3.begin(MacAddress);

  pinMode(Am1, OUTPUT);
  pinMode(Am2, OUTPUT); 
  pinMode(Bm1, OUTPUT);
  pinMode(Bm2, OUTPUT); 
  pinMode(Cm1, OUTPUT); //mod
  pinMode(Cm2, OUTPUT); //mod
  pinMode(Dm1, OUTPUT); //mod
  pinMode(Dm2, OUTPUT); //mod

  pinMode(STBY, OUTPUT); //mod

  servocapit.setPeriodHertz(50);
  servoangkat.setPeriodHertz(50);

  servocapit.attach(servo_capit, 500, 2400);
  servoangkat.attach(servo_angkat, 500, 2400);

  ledcSetup(PWMa, frequency, resolution);
  ledcSetup(PWMb, frequency, resolution);
  ledcSetup(PWMc, frequency, resolution);
  ledcSetup(PWMd, frequency, resolution); 

  ledcAttachPin(PinPWMa, PWMa);
  ledcAttachPin(PinPWMb, PWMb);
  ledcAttachPin(PinPWMc, PWMc); 
  ledcAttachPin(PinPWMd, PWMd); 

  ledcSetup(PWMe, frequency, resolution);
  ledcSetup(PWMf, frequency, resolution);
  ledcAttachPin(PinPWMe, PWMe);
  ledcAttachPin(PinPWMf, PWMf);

  u8g2.begin();
  // u8g2.setDisplayRotation(U8G2_R2);
  battery_begin();
}

void loop() {
  //joystick input
  int ly  = Ps3.data.analog.stick.ly;
  int lx  = Ps3.data.analog.stick.lx;
  int rx  = Ps3.data.analog.stick.rx;
  int ry  = Ps3.data.analog.stick.ry;  

  // speed control
  if (Ps3.data.analog.button.l2 > speedCalibrations[2]) {
    maxspeed = speedlimmit; }
  else if (Ps3.data.analog.button.l2 > 0) {
    maxspeed = speedlimmit*3/4; }
  else {maxspeed = speedlimmit/2;}

  // orher fungtion
  if (Start) {STBYStatus = !STBYStatus; delay(300);} digitalWrite(STBY, STBYStatus ? HIGH : LOW);    // Standby
  if (R3) {speedChanging();} speedlimmit = sc ? speedCalibrations[1] : speedCalibrations[0];                                   // Speed Change
  if (L1) {capit();}                                                                                // Capit
  if (Square) {rotation();}                                                           // Gripper lift
  // if (Circle) {capit2();}

  // Fungtion Calling
  griper();
  updateButton();
  battery_update();
  controlMecanum(-lx, ly, -rx);
  display();
}

// ===== API =====
void battery_begin() {
  analogReadResolution(ADC_BITS);
  analogSetPinAttenuation(BAT_PIN, ADC_11db); // ADC1, extend input range
  // init buffer with current reading
  uint16_t v = analogRead(BAT_PIN);
  for (int i = 0; i < NUM_SAMPLES; ++i) samples[i] = v;
  sampleIdx = 0;
  samplesSum = (uint32_t)v * NUM_SAMPLES;
  sampleCount = NUM_SAMPLES;

  // compute initial voltage
  float v_adc = ((float)v / (float)ADC_MAX) * VREF;
  batteryVoltage = v_adc * ((Res1 + Res2) / Res2);
  batteryVoltage = batteryVoltage * calib_scale + calib_offset;
}

void speedChanging() {
  unsigned long now = millis();
  if (now - timeC < 500) return; // cegah double trigger
  timeC = now;

  sc = !sc; 
}

void battery_update() {
  static unsigned long lastMs = 0;
  if (millis() - lastMs < 250) return;
  lastMs = millis();

  const int SAMPLES = 16;
  uint32_t sum = 0;

  for (int i = 0; i < SAMPLES; i++) {
    sum += analogRead(BAT_PIN);
  }

  float avg = sum / (float)SAMPLES;
  float v_adc = (avg / ADC_MAX) * VREF;

  batteryVoltage = v_adc * ((Res1 + Res2) / Res2);
}

// Ambil tegangan terakhir (V)
float getBatteryVoltage() {
  return batteryVoltage;
}

bool saveCalibration() {
  size_t writtenMotor = prefs.putBytes("motorCal", motorCalibration, sizeof(motorCalibration));
  size_t writtenServo = prefs.putBytes("servoCal", servoCalibration, sizeof(servoCalibration));
  size_t writtenSpeed = prefs.putBytes("speedCal", speedCalibrations, sizeof(speedCalibrations));

  bool ok = (writtenMotor == sizeof(motorCalibration)) &&
            (writtenServo == sizeof(servoCalibration)) &&
            (writtenSpeed == sizeof(speedCalibrations));

  Serial.println(ok ? "Saved cal & servo cal & speed cal" : "Save failed");
  u8g2.setCursor(16, 64);
  u8g2.print(ok ? "Saved" : "Failed");

  return ok;
}


void loadCalibration() {
  /* ===== LOAD MOTOR CALIBRATION (float) ===== */
  size_t lenMotor = prefs.getBytesLength("motorCal");
  if (lenMotor == sizeof(motorCalibration)) {
    float tmpMotor[5];
    prefs.getBytes("motorCal", tmpMotor, sizeof(tmpMotor));

    bool ok = true;
    for (int i = 0; i < 5; i++) {
      if (isnan(tmpMotor[i]) || tmpMotor[i] <= 0.0f || tmpMotor[i] > 5.0f) {
        ok = false;
        break;
      }
    }

    if (ok) {
      memcpy(motorCalibration, tmpMotor, sizeof(tmpMotor));
      Serial.println("Loaded motor calibration:");
    } else {
      Serial.println("Motor calibration invalid: using defaults");
    }
  } else {
    Serial.println("No motor calibration stored: using defaults");
  }

  for (int i = 0; i < 5; i++) {
    Serial.printf(" motor %d = %.3f\n", i, motorCalibration[i]);
  }


  /* ===== LOAD SERVO CALIBRATION (int 0–180) ===== */
  size_t lenServo = prefs.getBytesLength("servoCal");
  if (lenServo == sizeof(servoCalibration)) {
    int tmpServo[5];
    prefs.getBytes("servoCal", tmpServo, sizeof(tmpServo));

    bool ok = true;
    for (int i = 0; i < 5; i++) {
      if (tmpServo[i] < 0 || tmpServo[i] > 180) {
        ok = false;
        break;
      }
    }

    if (ok) {
      memcpy(servoCalibration, tmpServo, sizeof(tmpServo));
      Serial.println("Loaded servo calibration:");
    } else {
      Serial.println("Servo calibration invalid: using defaults");
    }
  } else {
    Serial.println("No servo calibration stored: using defaults");
  }

  for (int i = 0; i < 5; i++) {
    Serial.printf(" servo %d = %d\n", i, servoCalibration[i]);
  }

  /* ===== LOAD SPEED CALIBRATION (int) ===== */
  size_t lenSpeed = prefs.getBytesLength("speedCal");
  if (lenSpeed == sizeof(speedCalibrations)) {
    int tmpSpeed[4];
    prefs.getBytes("speedCal", tmpSpeed, sizeof(tmpSpeed));

    bool ok = true;
    for (int i = 0; i < 4; i++) {
      if (tmpSpeed[i] < 0 || tmpSpeed[i] > 255) {
        ok = false;
        break;
      }
    }

    if (ok) {
      memcpy(speedCalibrations, tmpSpeed, sizeof(tmpSpeed));
      Serial.println("Loaded speed calibration:");
    } else {
      Serial.println("Speed calibration invalid: using defaults");
    }
  } else {
    Serial.println("No speed calibration stored: using defaults");
  }

  for (int i = 0; i < 4; i++) {
    Serial.printf(" speed %d = %d\n", i, speedCalibrations[i]);
  }
}