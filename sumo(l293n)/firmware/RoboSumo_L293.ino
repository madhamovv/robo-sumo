#include <EEPROM.h>

// L293 / L293D dual H-bridge motor driver
const uint8_t ENA = 3,  IN1 = 4,  IN2 = 5;     // left motor  (ENA = PWM speed)
const uint8_t ENB = 11, IN3 = 9,  IN4 = 10;    // right motor (ENB = PWM speed)

enum { LEFT = 0, FRONT = 1, RIGHT = 2 };
const uint8_t TRIG[3] = {A1, A3, A5};
const uint8_t ECHO[3] = {A0, A2, A4};
const uint8_t BTN = 2;
const uint8_t SIG = 13;

#define DEBUG 1

// ---------------- TUNING ----------------
const int MAX_PWM = 255;
const int FRONT_RANGE = 30;
const int SIDE_RANGE = 25;
const int MIN_CM = 3;
const int CHARGE_SPD = 255;
const int START_SPD = 140;
const int RAMP_STEP = 40;
const int TURN_SPD = 200;
const int SEARCH_SPD = 140;
const uint8_t MIN_DELAY_S = 1;
const uint8_t MAX_DELAY_S = 15;
const unsigned long LONG_HOLD_MS = 1000;
const unsigned long SETTINGS_TIMEOUT_MS = 15000;
const unsigned long HOLD_MS = 80;
const unsigned long BRAKE_MS = 40;
const unsigned long CONTACT_MS = 1500;
const unsigned long SPIN_ON_MS = 220;
const unsigned long SPIN_OFF_MS = 90;
const unsigned long TURN_TIMEOUT_MS = 1500;
const unsigned long IGNORE_MS = 800;
const unsigned long PING_GAP_US = 6000;
const unsigned long ECHO_TIMEOUT_US = 12000;
const unsigned long FAST_END_MS = 1000;
const unsigned long BLINK_MS = 50;
const int NO_ECHO = 200;

// ---------------- STATE ----------------
enum Mode { M_SEARCH, M_TURN_L, M_TURN_R, M_CHARGE };
Mode mode = M_SEARCH;
const uint8_t SEQ[4] = {FRONT, LEFT, FRONT, RIGHT};
uint8_t seqIdx = 0;
int cmv[3] = {NO_ECHO, NO_ECHO, NO_ECHO};
int hits[3] = {0, 0, 0};
int lastDir = 1;
int curSpd = 0;
uint8_t startDelaySec = 5;
bool settingsOpen = false;
uint8_t tapCount = 0;
unsigned long lastActivity = 0;
unsigned long lastPing = 0, frontSeenAt = 0, lastRealFrontAt = 0;
unsigned long ignoreSideUntil = 0, turnStart = 0, lastPrint = 0;

// ---------------- MOTORS (L293 / L293D) ----------------
// EN low disables bridge outputs (coast).
void setMotor(uint8_t en, uint8_t inA, uint8_t inB, int spd) {
  spd = constrain(spd, -255, 255);
  if (spd > 0)      { digitalWrite(inA, HIGH); digitalWrite(inB, LOW);  analogWrite(en, spd); }
  else if (spd < 0) { digitalWrite(inA, LOW);  digitalWrite(inB, HIGH); analogWrite(en, -spd); }
  else              { digitalWrite(inA, LOW);  digitalWrite(inB, LOW);  analogWrite(en, 0); }
}
void drive(int l, int r) {
  l = (long)l * MAX_PWM / 255;
  r = (long)r * MAX_PWM / 255;
  setMotor(ENA, IN1, IN2, l);
  setMotor(ENB, IN3, IN4, r);
}
void brake() {
  setMotor(ENA, IN1, IN2, 0);
  setMotor(ENB, IN3, IN4, 0);
}

// ---------------- SENSORS ----------------
int readSensor(uint8_t i) {
  while (micros() - lastPing < PING_GAP_US) {}
  digitalWrite(TRIG[i], LOW); delayMicroseconds(3);
  digitalWrite(TRIG[i], HIGH); delayMicroseconds(10);
  digitalWrite(TRIG[i], LOW);
  lastPing = micros();
  unsigned long d = pulseIn(ECHO[i], HIGH, ECHO_TIMEOUT_US);
  if (d == 0) return NO_ECHO;
  int cm = d / 58;
  unsigned long now = millis();
  if (cm < MIN_CM) {
    if (i == FRONT && lastRealFrontAt && now - lastRealFrontAt < CONTACT_MS) return 1;
    return NO_ECHO;
  }
  if (i == FRONT && cm <= FRONT_RANGE) lastRealFrontAt = now;
  return cm;
}
void sensorTest() {
  Serial.println(F("SENSOR TEST (cm, 200 = no echo)"));
  while (true) {
    bool seen = false;
    for (uint8_t i = 0; i < 3; i++) {
      int cm = readSensor(i);
      Serial.print(cm); Serial.print(F("   "));
      if (cm <= (i == FRONT ? FRONT_RANGE : SIDE_RANGE)) seen = true;
    }
    Serial.println();
    digitalWrite(SIG, seen);
    delay(100);
  }
}

// ---------------- BEEPS ----------------
void beepN(uint8_t n) {
  for (uint8_t i = 0; i < n; i++) {
    digitalWrite(SIG, HIGH); delay(90);
    digitalWrite(SIG, LOW); delay(160);
  }
}
void beepFast(uint8_t n) {
  for (uint8_t i = 0; i < n; i++) {
    digitalWrite(SIG, HIGH); delay(60);
    digitalWrite(SIG, LOW); delay(60);
  }
}

// ---------------- BUTTON ----------------
uint8_t readButton() {
  if (digitalRead(BTN) != LOW) return 0;
  delay(30);
  unsigned long t = millis();
  while (digitalRead(BTN) == LOW) {
    if (millis() - t >= LONG_HOLD_MS) return 2;
  }
  delay(30);
  return 1;
}
void waitRelease() {
  while (digitalRead(BTN) == LOW) {}
  delay(30);
}

// ---------------- SETTINGS ----------------
void openSettings() {
  settingsOpen = true;
  tapCount = 0;
  lastActivity = millis();
  Serial.println(F("Settings open: tap N times for N seconds"));
  beepFast(3);
}
void closeSettings() {
  if (tapCount >= MIN_DELAY_S) {
    startDelaySec = min(tapCount, MAX_DELAY_S);
    EEPROM.update(0, startDelaySec);
  }
  settingsOpen = false;
  Serial.print(F("Settings closed. Delay (s): ")); Serial.println(startDelaySec);
  delay(200);
  beepN(3);
}
void waitAndScan(unsigned long ms) {
  unsigned long t0 = millis();
  while (millis() - t0 < ms) {
    unsigned long el = millis() - t0;
    if (el + FAST_END_MS >= ms) digitalWrite(SIG, (el / BLINK_MS) % 2 == 0);
    else digitalWrite(SIG, el % 1000 < 100);
    uint8_t s = SEQ[seqIdx];
    seqIdx = (seqIdx + 1) & 3;
    int cm = readSensor(s);
    cmv[s] = cm;
    int range = (s == FRONT) ? FRONT_RANGE : SIDE_RANGE;
    hits[s] = (cm <= range) ? min(hits[s] + 1, 3) : 0;
  }
  digitalWrite(SIG, LOW);
  if (hits[FRONT] >= 2) frontSeenAt = millis();
  else if (hits[LEFT] >= 2) lastDir = -1;
  else if (hits[RIGHT] >= 2) lastDir = 1;
}
void debugPrint(const char* st) {
#if DEBUG
  unsigned long now = millis();
  if (now - lastPrint < 100) return;
  lastPrint = now;
  Serial.print(F("L:")); Serial.print(cmv[LEFT]);
  Serial.print(F(" F:")); Serial.print(cmv[FRONT]);
  Serial.print(F(" R:")); Serial.print(cmv[RIGHT]);
  Serial.print(F(" -> ")); Serial.println(st);
#endif
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  drive(0, 0);
  for (uint8_t i = 0; i < 3; i++) { pinMode(TRIG[i], OUTPUT); pinMode(ECHO[i], INPUT); }
  pinMode(BTN, INPUT_PULLUP);
  pinMode(SIG, OUTPUT);
  delay(50);
  if (digitalRead(BTN) == LOW) sensorTest();
  startDelaySec = EEPROM.read(0);
  if (startDelaySec < MIN_DELAY_S || startDelaySec > MAX_DELAY_S) startDelaySec = 5;
  Serial.print(F("Ready. Delay (s): ")); Serial.println(startDelaySec);
  beepN(startDelaySec);
  while (true) {
    uint8_t b = readButton();
    if (b == 0) {
      if (settingsOpen && millis() - lastActivity > SETTINGS_TIMEOUT_MS) closeSettings();
      continue;
    }
    if (b == 2) {
      if (!settingsOpen) openSettings();
      else closeSettings();
      waitRelease();
    } else {
      if (settingsOpen) {
        if (tapCount < MAX_DELAY_S) tapCount++;
        lastActivity = millis();
        Serial.print(F("Taps: ")); Serial.println(tapCount);
        digitalWrite(SIG, HIGH); delay(40); digitalWrite(SIG, LOW);
      } else {
        waitAndScan(startDelaySec * 1000UL);
        break;
      }
    }
  }
  Serial.println(F("GO"));
  lastPing = micros();
}

// ---------------- MAIN LOOP ----------------
void loop() {
  uint8_t s = SEQ[seqIdx];
  seqIdx = (seqIdx + 1) & 3;
  int cm = readSensor(s);
  cmv[s] = cm;
  int range = (s == FRONT) ? FRONT_RANGE : SIDE_RANGE;
  hits[s] = (cm <= range) ? min(hits[s] + 1, 3) : 0;
  unsigned long now = millis();
  if (s == FRONT && hits[FRONT] >= 2) frontSeenAt = now;
  bool front = frontSeenAt && (now - frontSeenAt < HOLD_MS);
  bool sideOk = now >= ignoreSideUntil;
  bool leftSeen = sideOk && hits[LEFT] >= 2;
  bool rightSeen = sideOk && hits[RIGHT] >= 2;
  const char* st;
  if (front) {
    if (mode != M_CHARGE) curSpd = START_SPD;
    mode = M_CHARGE;
    curSpd = min(curSpd + RAMP_STEP, CHARGE_SPD);
    drive(curSpd, curSpd);
    st = "CHARGE";
  } else {
    if (mode == M_CHARGE) { brake(); delay(BRAKE_MS); mode = M_SEARCH; }
    if (leftSeen && (!rightSeen || cmv[LEFT] <= cmv[RIGHT])) {
      if (mode != M_TURN_L) { mode = M_TURN_L; turnStart = now; }
      lastDir = -1;
      drive(-TURN_SPD, TURN_SPD);
      st = "TURN LEFT";
      if (now - turnStart > TURN_TIMEOUT_MS) {
        ignoreSideUntil = now + IGNORE_MS; hits[LEFT] = 0; mode = M_SEARCH;
      }
    } else if (rightSeen) {
      if (mode != M_TURN_R) { mode = M_TURN_R; turnStart = now; }
      lastDir = 1;
      drive(TURN_SPD, -TURN_SPD);
      st = "TURN RIGHT";
      if (now - turnStart > TURN_TIMEOUT_MS) {
        ignoreSideUntil = now + IGNORE_MS; hits[RIGHT] = 0; mode = M_SEARCH;
      }
    } else {
      mode = M_SEARCH;
      static bool spinning = true;
      static unsigned long phaseAt = 0;
      if (now - phaseAt >= (spinning ? SPIN_ON_MS : SPIN_OFF_MS)) {
        spinning = !spinning; phaseAt = now;
      }
      if (spinning) { drive(SEARCH_SPD * lastDir, -SEARCH_SPD * lastDir); st = "SPIN"; }
      else { brake(); st = "LOOK"; }
    }
  }
  debugPrint(st);
}
