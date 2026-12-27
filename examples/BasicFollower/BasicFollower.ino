/*
 * Arduino Line Follower Toolkit - rule-based controller
 * Arduino Uno + TB6612FNG + 3 digital IR sensors.
 * Test with wheels raised before driving. MIT license.
 */
#include <Arduino.h>

const uint8_t LEFT_SENSOR = 2, CENTER_SENSOR = 3, RIGHT_SENSOR = 4;
const uint8_t PWMA = 5, PWMB = 6, AIN1 = 7, AIN2 = 8;
const uint8_t BIN1 = 9, BIN2 = 10, STBY = 11;
const uint8_t LINE_LEVEL = LOW; // Change to HIGH if your sensor is active-high.
const bool LEFT_REVERSED = false, RIGHT_REVERSED = false;
const int BASE_PWM = 105, MAX_PWM = 180, SEARCH_PWM = 75;
const unsigned long PERIOD_MS = 10, LOST_LIMIT_MS = 350;
unsigned long lastTick = 0, lastSeen = 0;
bool seenLine = false;
int lastDirection = 0;


void motor(uint8_t pwm, uint8_t in1, uint8_t in2, int speed, bool reversed) {
  speed = constrain(speed, 0, MAX_PWM);
  digitalWrite(in1, speed > 0 && !reversed ? HIGH : LOW);
  digitalWrite(in2, speed > 0 && reversed ? HIGH : LOW);
  analogWrite(pwm, speed);
}

void drive(int left, int right) {
  motor(PWMA, AIN1, AIN2, left, LEFT_REVERSED);
  motor(PWMB, BIN1, BIN2, right, RIGHT_REVERSED);
}

void setup() {
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(CENTER_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, LOW);
  const uint8_t outputs[] = {PWMA, PWMB, AIN1, AIN2, BIN1, BIN2};
  for (uint8_t pin : outputs) pinMode(pin, OUTPUT);
  drive(0, 0);
  digitalWrite(STBY, HIGH);
  lastTick = millis();
}

void loop() {
  const unsigned long now = millis();
  const unsigned long elapsed = now - lastTick;
  if (elapsed < PERIOD_MS) return;
  lastTick = now;

  const bool l = digitalRead(LEFT_SENSOR) == LINE_LEVEL;
  const bool c = digitalRead(CENTER_SENSOR) == LINE_LEVEL;
  const bool r = digitalRead(RIGHT_SENSOR) == LINE_LEVEL;
  const int count = int(l) + int(c) + int(r);

  if (count == 0) {
    
    // Briefly search in the last known direction, then stop.
    if (!seenLine || now - lastSeen >= LOST_LIMIT_MS || lastDirection == 0) {
      drive(0, 0);
    } else if (lastDirection < 0) {
      drive(0, SEARCH_PWM);
    } else {
      drive(SEARCH_PWM, 0);
    }
    return;
  }

  seenLine = true;
  lastSeen = now;
  // Turn toward the detected line. Adjacent sensors need a smaller correction.
  const int correction = (r && !l) ? (c ? 35 : 85) :
                         (l && !r) ? -(c ? 35 : 85) : 0;
  if (correction < 0) lastDirection = -1;
  else if (correction > 0) lastDirection = 1;
  // Positive correction turns right by speeding up the left wheel.
  drive(BASE_PWM + correction, BASE_PWM - correction);
}
