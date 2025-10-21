#ifndef Settings_H
#define Settings_H

#include <Ps3Controller.h>
#include <ESP32Servo.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <Preferences.h>

extern Preferences prefs;

// ===== GLOBAL OBJECTS =====
extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;
extern Servo servocapit;
extern Servo servoangkat;

// ===== MAC ADDRESS =====
extern const char* MacAddress;

// ===== SERVO SETTINGS =====
extern int ServoGrip;
extern int ServoRL;
extern int ServoUD;
extern int servoSpeed;
extern int G1;
extern int G2;

// ===== BUTTON FLAGS =====
extern bool Grip;
extern bool Up;
extern bool Down;
extern bool Right;
extern bool Left;
extern bool UpArrow;
extern bool DownArrow;
extern bool RightArrow;
extern bool LeftArrow;
extern bool ResetPosition;
extern bool StanBY;
extern bool speedChange;
extern bool SpeedUp;
extern bool SpeedDown;
extern bool idlebutton, SaveButton;

// ===== TIMING =====
extern unsigned long timeA, timeB, timeC;

// ===== MOTOR SETTINGS =====
extern const int DEADZONE;
extern const int MIN_BRAKE_PWM;
extern int speedlimmit;
extern int maxspeed;
extern int motorFrontLeft, motorFrontRight, motorRearLeft, motorRearRight;
extern float motorCalibration[4];

// ===== PIN DEFINITIONS =====
extern const int servo_capit;
extern const int servo_angkat;

// PWM Channels
extern int PWMa, PWMb, PWMc, PWMd;

// PWM Pin Outputs
extern const int PinPWMa, PinPWMb, PinPWMc, PinPWMd;

// Motor Direction Pins
extern const int Am1, Am2, Bm1, Bm2, Cm1, Cm2, Dm1, Dm2;

// Standby Pin
extern const int STBY;

// ===== STATUS FLAGS =====
extern bool capiton;
extern bool STBYStatus;
extern bool sl;
extern bool sc;
extern bool idle, idlePage, idleState;

// ===== DISPLAY =====
extern int frequency;
extern int resolution;
extern int displayPage;
extern int valpos, i;

// ===== BATTERY MONITORING =====
extern const int BAT_PIN;
extern const float R1;
extern const float R2;
extern const int ADC_BITS;
extern const int ADC_MAX;
extern const float VREF;
extern const int NUM_SAMPLES;
extern const unsigned long SAMPLE_INTERVAL_MS;
extern float calib_scale;
extern float calib_offset;

// Battery monitoring runtime variables
extern uint16_t samples[];
extern int sampleIdx;
extern uint32_t samplesSum;
extern int sampleCount;
extern unsigned long lastSampleMillis;
extern float batteryVoltage;

// ===== ACCELERATION/RAMPING =====
extern int currentPWMval[4];
extern unsigned long lastRampMillis;
extern float accelPerMs;

// ===== FUNCTIONS =====
void updateButton();
float getBatteryVoltage();

// Battery functions
void battery_begin();
void battery_update();

// Motor and servo control functions
void controlMecanum(int x, int y, int rotation);
void capit();
void ReposisionGripper();
void griper();

// Display functions
void idleDisplay();
void nameDisplay();
void AccelSetting();
void mainDisplay();

// Speed control functions
void speedChanging();

void loadCalibration();
bool saveCalibration();

#endif