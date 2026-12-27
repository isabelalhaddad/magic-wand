/*
  Magic Wand Remote, version 1

  Hold the button and flick your wrist. The wand sends the infrared code
  you taught it for that movement.

  Board:   ESP32 Dev Module
  Library: IRremote by shirriff, z3t0, ArminJo (version 4.x)

  Wiring (power every module from 3V3, never 5V):
    Motion sensor (MPU-9250/6500/9255 board)
                 VCC -> 3V3   GND -> GND   SDA -> GPIO 21   SCL -> GPIO 22
    IR receiver  +   -> 3V3   -   -> GND   S   -> GPIO 27
                 (confirm which pin is which before powering it)
    IR emitter                -   -> GND   S   -> 100 ohm resistor -> GPIO 26
    Button       +   -> 3V3   -   -> GND   S   -> GPIO 25

  Serial Monitor at 115200 baud. Commands:
    L = learn a gesture    P = print what is saved    C = clear everything
*/

#include <Wire.h>
#include <Preferences.h>

const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int PIN_BUTTON = 25;
const int PIN_IR_SEND = 26;
const int PIN_IR_RECV = 27;

#define IR_SEND_PIN 26
#include <IRremote.hpp>

// ---------- Settings you can tune ----------
const float FLICK_SPEED = 250.0;          // deg/s needed to count as a flick
const unsigned long WINDOW_MS = 60;       // how long to watch once a flick starts
const unsigned long LEARN_TIMEOUT = 15000;

// ---------- Gestures ----------
const int GESTURE_COUNT = 6;
const char *GESTURE_NAMES[GESTURE_COUNT] = {
  "X positive", "X negative",
  "Y positive", "Y negative",
  "Z positive", "Z negative"
};

struct SavedCode {
  uint8_t protocol;
  uint8_t bits;
  uint16_t address;
  uint16_t command;
  uint16_t extra;
  uint8_t used;
};

SavedCode codes[GESTURE_COUNT];
Preferences store;

// ---------- Motion sensor ----------
const uint8_t MPU = 0x68;
float bias[3] = {0, 0, 0};

bool writeMpu(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

// Reads rotation speed in degrees per second.
bool readGyro(float g[3]) {
  Wire.beginTransmission(MPU);
  Wire.write(0x43);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)MPU, 6) != 6) return false;
  for (int i = 0; i < 3; i++) {
    uint8_t hi = Wire.read();
    uint8_t lo = Wire.read();
    int16_t raw = (int16_t)((hi << 8) | lo);
    g[i] = raw / 32.8 - bias[i];          // 32.8 counts per deg/s at +-1000
  }
  return true;
}

bool startMpu() {
  if (!writeMpu(0x6B, 0x00)) return false;  // wake up
  delay(100);
  writeMpu(0x1A, 0x03);                     // smooth out vibration
  writeMpu(0x1B, 0x10);                     // range +-1000 deg/s

  // A still gyro never reads exactly zero, so measure the error and remove it.
  float sum[3] = {0, 0, 0};
  int good = 0;
  for (int n = 0; n < 200; n++) {
    float g[3];
    if (readGyro(g)) {
      for (int i = 0; i < 3; i++) sum[i] += g[i];
      good++;
    }
    delay(5);
  }
  if (good == 0) return false;
  for (int i = 0; i < 3; i++) bias[i] = sum[i] / good;
  return true;
}

// ---------- Flick detection ----------
bool flickStarted = false;
bool flickDone = false;
unsigned long flickStart = 0;
float turned[3];

void resetFlick() {
  flickStarted = false;
  flickDone = false;
}

// Call repeatedly while the button is held. Returns 0 to 5 once per press,
// otherwise -1. The first fast movement wins, so the return stroke is ignored.
int detectFlick(const float g[3], unsigned long now) {
  if (flickDone) return -1;

  if (!flickStarted) {
    bool fast = false;
    for (int i = 0; i < 3; i++) {
      if (fabs(g[i]) > FLICK_SPEED) fast = true;
    }
    if (!fast) return -1;
    flickStarted = true;
    flickStart = now;
    for (int i = 0; i < 3; i++) turned[i] = 0;
  }

  for (int i = 0; i < 3; i++) turned[i] += g[i];
  if (now - flickStart < WINDOW_MS) return -1;

  int axis = 0;
  for (int i = 1; i < 3; i++) {
    if (fabs(turned[i]) > fabs(turned[axis])) axis = i;
  }
  flickDone = true;
  return axis * 2 + (turned[axis] < 0 ? 1 : 0);
}

int pollGesture() {
  static unsigned long lastRead = 0;
  if (digitalRead(PIN_BUTTON) == HIGH) {    // not pressed
    resetFlick();
    return -1;
  }
  unsigned long now = millis();
  if (now - lastRead < 5) return -1;
  lastRead = now;
  float g[3];
  if (!readGyro(g)) return -1;
  return detectFlick(g, now);
}

// ---------- Saving and sending ----------
void saveCodes() {
  store.putBytes("codes", codes, sizeof(codes));
}

void printCodes() {
  for (int i = 0; i < GESTURE_COUNT; i++) {
    Serial.printf("%-11s ", GESTURE_NAMES[i]);
    if (codes[i].used) {
      Serial.printf("protocol %u, address 0x%X, command 0x%X\n",
                    codes[i].protocol, codes[i].address, codes[i].command);
    } else {
      Serial.println("empty");
    }
  }
}

void sendCode(int gesture) {
  if (!codes[gesture].used) {
    Serial.println("Nothing saved for this gesture. Type L to teach it.");
    return;
  }
  IRData d = {};
  d.protocol = (decode_type_t)codes[gesture].protocol;
  d.numberOfBits = codes[gesture].bits;
  d.address = codes[gesture].address;
  d.command = codes[gesture].command;
  d.extra = codes[gesture].extra;

  IrReceiver.stop();                        // do not hear our own signal
  IrSender.write(&d, 2);                    // send, plus 2 repeats
  IrReceiver.start();
  Serial.println("Sent.");
}

void learn() {
  Serial.println("Hold the button and do the gesture you want to teach...");
  resetFlick();
  int gesture = -1;
  unsigned long start = millis();
  while (gesture < 0) {
    if (millis() - start > LEARN_TIMEOUT) {
      Serial.println("Timed out.");
      return;
    }
    gesture = pollGesture();
    delay(1);
  }

  Serial.printf("Got %s. Now press a button on your real remote...\n",
                GESTURE_NAMES[gesture]);
  IrReceiver.resume();
  start = millis();
  while (millis() - start < LEARN_TIMEOUT) {
    if (IrReceiver.decode()) {
      IRData d = IrReceiver.decodedIRData;
      IrReceiver.resume();
      bool repeat = d.flags & IRDATA_FLAGS_IS_REPEAT;
      bool known = d.protocol != UNKNOWN && d.protocol != PULSE_DISTANCE &&
                   d.protocol != PULSE_WIDTH;
      if (known && !repeat) {
        codes[gesture] = {(uint8_t)d.protocol, (uint8_t)d.numberOfBits,
                          (uint16_t)d.address, (uint16_t)d.command,
                          (uint16_t)d.extra, 1};
        saveCodes();
        Serial.println("Saved.");
        return;
      }
      if (!known) Serial.println("Unclear signal, press it again...");
    }
    delay(1);
  }
  Serial.println("Timed out. This remote may use a format version 1 cannot copy.");
}

// ---------- Main program ----------
void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);

  Serial.println("\nKeep the wand still...");
  while (!startMpu()) {
    Serial.println("Motion sensor not found. Check SDA, SCL and power.");
    delay(2000);
  }

  IrReceiver.begin(PIN_IR_RECV, DISABLE_LED_FEEDBACK);
  IrSender.begin();

  memset(codes, 0, sizeof(codes));
  store.begin("wand", false);
  if (store.getBytesLength("codes") == sizeof(codes)) {
    store.getBytes("codes", codes, sizeof(codes));
  }
  Serial.println("Ready. L = learn, P = print, C = clear.");
}

void loop() {
  if (Serial.available()) {
    char c = toupper(Serial.read());
    if (c == 'L') learn();
    if (c == 'P') printCodes();
    if (c == 'C') {
      memset(codes, 0, sizeof(codes));
      saveCodes();
      Serial.println("Cleared.");
    }
  }

  int gesture = pollGesture();
  if (gesture >= 0) {
    Serial.println(GESTURE_NAMES[gesture]);
    sendCode(gesture);
  }
}
