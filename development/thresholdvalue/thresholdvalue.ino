// Motor Control Pins
#define MOTOR_LEFT_EN 3
#define MOTOR_LEFT_IN1 4
#define MOTOR_LEFT_IN2 5
#define MOTOR_RIGHT_EN 6
#define MOTOR_RIGHT_IN1 7
#define MOTOR_RIGHT_IN2 8

// Sensor Pins33
#define LEFT_SENSOR A1
#define RIGHT_SENSOR A0

// Threshold for detecting the line
int threshold = 500;  // Adjust based on your sensor readings

void setup() {
  Serial.begin(9600);
  
  // Initialize motor control pins
  pinMode(MOTOR_LEFT_EN, OUTPUT);
  pinMode(MOTOR_LEFT_IN1, OUTPUT);
  pinMode(MOTOR_LEFT_IN2, OUTPUT);
  pinMode(MOTOR_RIGHT_EN, OUTPUT);
  pinMode(MOTOR_RIGHT_IN1, OUTPUT);
  pinMode(MOTOR_RIGHT_IN2, OUTPUT);
  
  // Initialize sensors
  pinMode(LEFT_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);
}

void loop() {
  // Read sensor values
  int leftSensorValue = analogRead(LEFT_SENSOR);
  int rightSensorValue = analogRead(RIGHT_SENSOR);
  
  // Print sensor values for debugging
  Serial.print("Left Sensor: ");
  Serial.print(leftSensorValue);
  Serial.print("\tRight Sensor: ");
  Serial.println(rightSensorValue);

  // Line-following logic based on sensor values
  if (leftSensorValue < threshold && rightSensorValue > threshold) {
    // Line detected by the left sensor, turn left
    moveLeft();
  } else if (rightSensorValue < threshold && leftSensorValue > threshold) {
    // Line detected by the right sensor, turn right
    moveRight();
  } else if (leftSensorValue < threshold && rightSensorValue < threshold) {
    // Both sensors detect the line, move forward
    moveForward();
  } else {
    // No line detected, slow down (or stop)
    slowDown();
  }

  delay(100);  // Small delay for stability
}

// Motor control functions
void moveForward() {
  analogWrite(MOTOR_LEFT_EN, 80); // Full speed forward
  analogWrite(MOTOR_RIGHT_EN, 80);
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void moveLeft() {
  analogWrite(MOTOR_LEFT_EN, 80); // Slow down left motor
  analogWrite(MOTOR_RIGHT_EN, 100); // Full speed right motor
  digitalWrite(MOTOR_LEFT_IN1, LOW);
  digitalWrite(MOTOR_LEFT_IN2, HIGH);  // Left motor in reverse
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void moveRight() {
  analogWrite(MOTOR_LEFT_EN, 100); // Full speed left motor
  analogWrite(MOTOR_RIGHT_EN, 80); // Slow down right motor
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, HIGH);  // Right motor in reverse
}

void slowDown() {
  analogWrite(MOTOR_LEFT_EN, 80); // Slow both motors
  analogWrite(MOTOR_RIGHT_EN, 80);
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}