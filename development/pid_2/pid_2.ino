#include <QTRSensors.h>

// Constants
#define NUM_SENSORS 8
#define MOTOR_LEFT_EN 3
#define MOTOR_LEFT_IN1 4
#define MOTOR_LEFT_IN2 5
#define MOTOR_RIGHT_EN 6
#define MOTOR_RIGHT_IN1 7
#define MOTOR_RIGHT_IN2 8

// QTRSensor object
QTRSensors qtr;
uint16_t sensorValues[NUM_SENSORS];

void setup() {
  Serial.begin(9600);
  
  // Initialize motor control pins
  pinMode(MOTOR_LEFT_EN, OUTPUT);
  pinMode(MOTOR_LEFT_IN1, OUTPUT);
  pinMode(MOTOR_LEFT_IN2, OUTPUT);
  pinMode(MOTOR_RIGHT_EN, OUTPUT);
  pinMode(MOTOR_RIGHT_IN1, OUTPUT);
  pinMode(MOTOR_RIGHT_IN2, OUTPUT);

  // Initialize QTR sensor with analog pins A0-A7
  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]) {A0, A1, A2, A3, A4, A5, A6, A7}, NUM_SENSORS); 

  // Optionally, calibrate sensors here if needed
  // e.g. qtr.calibrate();
}

void loop() {
  // Read sensor values
  qtr.read(sensorValues);

  // Compute the weighted average of sensor positions
  int position = computePosition();

  // Print sensor values for debugging
  Serial.print("Position: ");
  Serial.println(position);
  Serial.print("Sensor Values: ");
  for (int i = 0; i < NUM_SENSORS; i++) {
    Serial.print(sensorValues[i]);
    Serial.print("\t");
  }
  Serial.println();

  // Control logic based on line position
  if (position < 2000) { // Line detected more on the left
    moveLeft();
  } else if (position > 4000) { // Line detected more on the right
    moveRight();
  } else { // Line is centered
    moveForward();
  }
}

int computePosition() {
  long int weightedSum = 0;
  long int total = 0;

  for (int i = 0; i < NUM_SENSORS; i++) {
    weightedSum += sensorValues[i] * (i * 1000); // Sensor index weighted by position
    total += sensorValues[i];
  }

  if (total != 0) {
    return weightedSum / total; // Return the center of the line
  } else {
    return 3500; // Default position (middle of the sensor array)
  }
}

// Motor control functions
void moveForward() {
  analogWrite(MOTOR_LEFT_EN, 255); // Full speed forward
  analogWrite(MOTOR_RIGHT_EN, 255);
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void moveLeft() {
  analogWrite(MOTOR_LEFT_EN, 150); // Slow down left motor
  analogWrite(MOTOR_RIGHT_EN, 255); // Full speed right motor
  digitalWrite(MOTOR_LEFT_IN1, LOW);
  digitalWrite(MOTOR_LEFT_IN2, HIGH); // Left motor goes in reverse for sharp left turn
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void moveRight() {
  analogWrite(MOTOR_LEFT_EN, 255); // Full speed left motor
  analogWrite(MOTOR_RIGHT_EN, 150); // Slow down right motor
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, HIGH); // Right motor goes in reverse for sharp right turn
}
