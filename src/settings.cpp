#include "Settings.h"

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
Servo servocapit;
Servo servoangkat;

const char* MacAddress = "00:00:00:00:00:00";
int ServoGrip = 0;
int ServoRL = 0;
int ServoUD = 0;
int servoSpeed = 0;
int G1 = 0;
int G2 = 0;

bool Grip = false;
bool Up = false;
bool Down = false;
bool idlebutton = false;
bool Right = false;
bool ResetPosition = false;
bool StanBY = false;
bool speedChange = false;
bool SpeedUp = false;
bool SpeedDown = false;
bool UpArrow = false;
bool DownArrow = false;
bool RightArrow = false;
bool LeftArrow = false;

unsigned long timeA = 0, timeB = 0, timeC = 0;

const int DEADZONE = 10;
int MIN_BRAKE_PWM = 30;
int speedlimmit = 255;
int maxspeed = 255;
int motorFrontLeft = 0, motorFrontRight = 0, motorRearLeft = 0, motorRearRight = 0;

const int servo_capit = 15;
const int servo_angkat = 16;

int PWMa = 0, PWMb = 1, PWMc = 2, PWMd = 3;

const int PinPWMa = 25;
const int PinPWMb = 26;
const int PinPWMc = 27;
const int PinPWMd = 14;

const int Am1 = 2, Am2 = 4;
const int Bm1 = 5, Bm2 = 18;
const int Cm1 = 19, Cm2 = 21;
const int Dm1 = 22, Dm2 = 23;

const int STBY = 32;

bool DefaultControl = true;
bool capiton = false;
bool STBYStatus = false;
bool sl = false;
bool sc = false;
bool idle = false;

int frequency = 5000;
int resolution = 8;
int displayPage = 0;
int valpos = 0;

const int BAT_PIN = 34;
const float R1 = 100000.0f;
const float R2 = 10000.0f;
const int ADC_BITS = 12;
const int ADC_MAX = 4095;
const float VREF = 3.3f;
const int NUM_SAMPLES = 10;
const unsigned long SAMPLE_INTERVAL_MS = 500;
float calib_scale = 1.0f;
float calib_offset = 0.0f;

uint16_t samples[NUM_SAMPLES] = {0};
int sampleIdx = 0;
uint32_t samplesSum = 0;
int sampleCount = 0;
unsigned long lastSampleMillis = 0;
float batteryVoltage = 0.0f;

int currentPWMval[4] = {0, 0, 0, 0};
unsigned long lastRampMillis = 0;
float accelPerMs = 0.5f;

void updateButton() {
}
