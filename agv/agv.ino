// AGV: PID line following with obstacle stop and colour markers, on an Arduino Uno with an L298N.
//
// Priority each cycle:
//   1. Obstacle closer than OBSTACLE_CM: stop.
//   2. Red patch under the robot: drive straight across it at normal speed.
//   3. Otherwise follow the line with PID, at SLOW_SPEED inside a green zone and NORMAL_SPEED elsewhere.
//   4. Line lost for LOST_LINE_STOP_MS: stop.

#include "agv_logic.h"

// IR line sensors: LOW means the sensor is over the black line.
const int LEFT_IR = 8;
const int RIGHT_IR = 9;

// L298N motor driver. ENA and ENB set the speed, so they must be PWM pins (on the Uno: 3, 5, 6, 9, 10, 11).
const int IN1 = 3;  // left motor forward
const int IN2 = 4;  // left motor backward
const int IN3 = 7;  // right motor forward
const int IN4 = 6;  // right motor backward
const int ENA = 10; // left motor speed (PWM)
const int ENB = 5;  // right motor speed (PWM)

// HC-SR04 ultrasonic sensor.
const int TRIG = 11;
const int ECHO = 12;

// TCS3200 colour sensor.
const int S0 = A5;
const int S1 = A4;
const int S2 = A1;
const int S3 = A0;
const int COLOUR_OUT = 13;

// Speeds are PWM values from 0 to 255.
const int NORMAL_SPEED = 150;
const int SLOW_SPEED = 100;
const int MAX_SPEED = 220;

const int OBSTACLE_CM = 15;
const unsigned long LOST_LINE_STOP_MS = 1000;
const unsigned long LOOP_MS = 20;
const float COLOUR_MARGIN = 0.8;  // a colour must read 20% stronger than the other two

// PID gains, in PWM steps per unit of error. Tune these on your track: raise KP until the robot
// wobbles, then raise KD to calm the wobble. KI corrects a steady drift to one side.
Pid pid(60.0, 2.0, 40.0, 20.0);

int lastError = 0;
unsigned long lineSeenAt = 0;
unsigned long loopCount = 0;

void setup() {
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(COLOUR_OUT, INPUT);

  // S0 HIGH, S1 LOW: 20% output frequency scaling, which suits pulseIn on the Uno.
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.begin(9600);
  stopMotors();
  lineSeenAt = millis();
}

void loop() {
  unsigned long now = millis();
  bool leftOnLine = digitalRead(LEFT_IR) == LOW;
  bool rightOnLine = digitalRead(RIGHT_IR) == LOW;
  long distance = readDistanceCm();
  Colour colour = readColour();

  if (distance > 0 && distance < OBSTACLE_CM) {
    stopMotors();
    pid.reset();
    report("obstacle", leftOnLine, rightOnLine, distance, colour, 0, 0);
    delay(LOOP_MS);
    return;
  }

  if (colour == COLOUR_RED) {
    // The black line may be hidden under the red patch: cross it straight.
    drive(NORMAL_SPEED, NORMAL_SPEED);
    pid.reset();
    lineSeenAt = now;
    report("red: straight", leftOnLine, rightOnLine, distance, colour, NORMAL_SPEED, NORMAL_SPEED);
    delay(LOOP_MS);
    return;
  }

  if (leftOnLine || rightOnLine) {
    lineSeenAt = now;
  } else if (now - lineSeenAt > LOST_LINE_STOP_MS) {
    stopMotors();
    pid.reset();
    lastError = 0;
    report("line lost", leftOnLine, rightOnLine, distance, colour, 0, 0);
    delay(LOOP_MS);
    return;
  }

  int error = lineError(leftOnLine, rightOnLine, lastError);
  if (leftOnLine != rightOnLine) lastError = error;  // remember which side the line was last seen on

  int baseSpeed = (colour == COLOUR_GREEN) ? SLOW_SPEED : NORMAL_SPEED;
  int left, right;
  wheelSpeeds(baseSpeed, pid.update(error), MAX_SPEED, left, right);
  drive(left, right);
  report(colour == COLOUR_GREEN ? "green: slow PID" : "PID", leftOnLine, rightOnLine, distance, colour, left, right);

  delay(LOOP_MS);
}

// Both motors forward at the given PWM speeds.
void drive(int leftSpeed, int rightSpeed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// Distance in cm, or 0 when nothing echoes back within about 4 m.
long readDistanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long duration = pulseIn(ECHO, HIGH, 25000UL);  // timeout so a missing echo cannot stall the robot
  return duration * 0.034 / 2;
}

unsigned long readChannel(int s2, int s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(2);
  return pulseIn(COLOUR_OUT, LOW, 20000UL);
}

Colour readColour() {
  unsigned long red = readChannel(LOW, LOW);
  unsigned long green = readChannel(HIGH, HIGH);
  unsigned long blue = readChannel(LOW, HIGH);
  return dominantColour(red, green, blue, COLOUR_MARGIN);
}

// Prints the robot's state about twice a second; printing every cycle would slow the loop down.
void report(const char *action, bool leftOnLine, bool rightOnLine, long distance, Colour colour, int left, int right) {
  if (loopCount++ % 10 != 0) return;
  static const char *names[] = {"none", "red", "green", "blue"};
  Serial.print(action);
  Serial.print(" | IR L:");
  Serial.print(leftOnLine ? "line" : "-");
  Serial.print(" R:");
  Serial.print(rightOnLine ? "line" : "-");
  Serial.print(" | ");
  Serial.print(distance);
  Serial.print(" cm | colour: ");
  Serial.print(names[colour]);
  Serial.print(" | speed L:");
  Serial.print(left);
  Serial.print(" R:");
  Serial.println(right);
}
