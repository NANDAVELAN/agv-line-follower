#include <L298N.h>
#include <QTRSensors.h>

#define AIN1 7
#define BIN1 8
#define AIN2 9
#define BIN2 10
#define PWMA 5
#define PWMB 6

L298N motor1(PWMA, AIN1, AIN2);
L298N motor2(PWMB, BIN1, BIN2);

QTRSensors qtr;

const uint8_t SensorCount = 6;
uint16_t sensorValues[SensorCount];
int threshold[SensorCount];

float Kp = 1.0;
float Ki = 0.0;  // You can increase this to see if it improves response
float Kd = 0.5;

float Pvalue;
float Ivalue;
float Dvalue;

int previousError = 0, error = 0;
int lsp, rsp;
int lfspeed = 100;

int buttoncalibrate = 2;

unsigned long debounceDelay = 50;
unsigned long lastDebounceTime = 0;
int lastButtonState = HIGH;
int buttonState = HIGH;

void setup() {
  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){ A0, A1, A2, A3, A4, A5 }, SensorCount);

  delay(500);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(buttoncalibrate, INPUT_PULLUP);
  digitalWrite(LED_BUILTIN, HIGH);

  Serial.begin(115200);
  Serial.println("Robot Started! Waiting for calibration...");

  while (digitalRead(buttoncalibrate) == HIGH) {
    debounceButton();
  }

  calibration();

  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("Calibration done. Threshold values:");

  for (uint8_t i = 0; i < SensorCount; i++) {
    threshold[i] = (qtr.calibrationOn.minimum[i] + qtr.calibrationOn.maximum[i]) / 2;
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" threshold: ");
    Serial.println(threshold[i]);
  }

  delay(1000);
}

void debounceButton() {
  int reading = digitalRead(buttoncalibrate);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) {
        Serial.println("Calibration button pressed!");
      }
    }
  }

  lastButtonState = reading;
}

void loop() {
  if (isLineDetected()) {
    robot_control();
  } else {
    motor_drive(0, 0);  // Stop motors if no line detected
  }
}

bool isLineDetected() {
  for (int i = 0; i < SensorCount; i++) {
    if (sensorValues[i] < 800) {  // Adjust the threshold as needed
      return true;
    }
  }
  return false;
}

void calibration() {
  Serial.println("Calibrating sensors...");
  for (uint16_t i = 0; i < 400; i++) {
    qtr.calibrate();
  }
  Serial.println("Calibration complete");
}

void robot_control() {
  uint16_t position = qtr.readLineBlack(sensorValues);
  error = 2500 - position;  // Adjust for your number of sensors
  Serial.print("Line position: ");
  Serial.println(position);
  Serial.print("Error: ");
  Serial.println(error);

  if (isLineLost()) {
    Serial.println("Line lost! Slowing down...");
    motor_drive(50, 50);  // Slow down while searching for the line
  } else {
    PID_Linefollow(error);
  }
}

bool isLineLost() {
  for (int i = 0; i < SensorCount; i++) {
    if (sensorValues[i] < 980) {  // Adjust this threshold as needed
      return false;
    }
  }
  return true;
}

void PID_Linefollow(int error) {
  int P = error;
  static int I = 0;  // Accumulated error for integral calculation
  I += error;        // Cumulative sum of errors
  int D = error - previousError;

  Pvalue = Kp * P;
  Ivalue = Ki * I;
  Dvalue = Kd * D;

  float PIDvalue = Pvalue + Ivalue + Dvalue;
  previousError = error;

  lsp = lfspeed - PIDvalue;
  rsp = lfspeed + PIDvalue;

  // Constrain speed values
  lsp = constrain(lsp, -255, 255);
  rsp = constrain(rsp, -255, 255);

  Serial.print("Left speed: ");
  Serial.print(lsp);
  Serial.print(" Right speed: ");
  Serial.println(rsp);

  motor_drive(lsp, rsp);
}

void motor_drive(int left, int right) {
  Serial.print("Driving motors. Left: ");
  Serial.print(left);
  Serial.print(" Right: ");
  Serial.println(right);

  if (right > 0) {
    motor2.setSpeed(right);
    motor2.forward();
  } else {
    motor2.setSpeed(-right);
    motor2.backward();
  }

  if (left > 0) {
    motor1.setSpeed(left);
    motor1.forward();
  } else {
    motor1.setSpeed(-left);
    motor1.backward();
  }
}