#include "Settings.h"

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
Preferences prefs;

// MacAddres
const char* MacAddress = "12:13:27:45:11:ab";

// servo default
int ServoGrip = 100;
int ServoUD = 0;

int servoSpeed = 5; 

// button declarations
bool sl, idleState, STBYStatus;
bool sc = true, rotate = false;
bool L1, L2, L3, R1, R2, R3, Up, Down, Left, Right, Triagnle, Circle, Cross, Square, Select, Start;

int capiton = 0;

float motorCalibration[5] = { 1.00f, 1.00f, 1.00f, 1.00f, 5.00f};

int servoCalibration[5] = { 180, 30, 0, 20, 180};

int speedCalibrations[4] = {255, 128, 250, 1};

// Button settings
void updateButton() {
  L1             = Ps3.data.button.l1;
  L2             = Ps3.data.button.l2;
  L3             = Ps3.data.button.l3;
  R1             = Ps3.data.button.r1;
  R2             = Ps3.data.button.r2;
  R3             = Ps3.data.button.r3;
  Up             = Ps3.data.button.up;
  Down           = Ps3.data.button.down;
  Left           = Ps3.data.button.left;
  Right          = Ps3.data.button.right;
  Triagnle       = Ps3.data.button.triangle; 
  Circle         = Ps3.data.button.circle;
  Cross          = Ps3.data.button.cross;
  Square         = Ps3.data.button.square;
  Select         = Ps3.data.button.select;
  Start          = Ps3.data.button.start;
}

const int DEADZONE = 15;
const int MIN_BRAKE_PWM = 30;

Servo servocapit;
Servo servoangkat;

const int servo_capit = 26;
const int servo_angkat = 27;

int speedlimmit = 128;
int maxspeed, motorFrontLeft, motorFrontRight, motorRearLeft, motorRearRight, i;

int G1 = ServoUD;
int G2 = ServoGrip;

int PWMa = 3;
int PWMb = 4;
int PWMc = 5; // placeholder
int PWMd = 6; // placeholder

int PWMe = 7;
int PWMf = 8;

const int PinPWMc = 15;
const int PinPWMd = 5;
const int PinPWMa = 18; // placeholder
const int PinPWMb = 25; // placeholder

const int PinPWMe = 14; 
const int PinPWMf = 12; 

const int Cm2 = 0;
const int Cm1 = 2;
const int Dm2 = 16;
const int Dm1 = 17;
const int Am1 = 23; // placeholder
const int Am2 = 19; // placeholder
const int Bm1 = 32; // placeholder
const int Bm2 = 33; // placeholder

const int STBY = 4;

// anti double click
unsigned long timeA, timeB, timeC, timeD;  

int frequency = 30000;
int resolution = 8;
int displayPage, valpos = 1;
// ===== CONFIG =====
const int BAT_PIN = 35;            // ADC1 pin (GPIO34 recommended)
const float Res1 = 1000000.0f;        // top resistor (ohm)
const float Res2 = 330000.0f;         // bottom resistor (ohm)
const int ADC_BITS = 12;           // 12-bit ADC
const int ADC_MAX = (1 << ADC_BITS) - 1; // 4095
const float VREF = 3.3f;           // nominal reference
const int NUM_SAMPLES = 32;         // moving window size (8 is light & stable)
const unsigned long SAMPLE_INTERVAL_MS = 50; // sample throttle (ms)

// optional calibration (kalibrasi setelah ukur dengan multimeter jika perlu)
float calib_scale = 0.6792453f;
float calib_offset = 3.5660377f;


// ===== internal state =====
uint16_t samples[NUM_SAMPLES];
int sampleIdx = 0;
uint32_t samplesSum = 0;
int sampleCount = 0;
unsigned long lastSampleMillis = 0;
float batteryVoltage = 0.0f; // latest computed voltage

// ======== RAMP / ACCEL GLOBALS ========
int currentPWMval[4] = {0, 0, 0, 0}; // nilai PWM saat ini yang dikirim ke motor (ramped)
unsigned long lastRampMillis = 0;

// float accelPerMs = 5.0f; 