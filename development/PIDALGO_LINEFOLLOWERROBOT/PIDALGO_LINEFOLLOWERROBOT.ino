// Pin assignments for IR sensors
const int leftSensor = 8;  // Left IR sensor
const int rightSensor = 9; // Right IR sensor

// Pin assignments for motor driver
const int motorLeftForward = 4;  // IN1
const int motorLeftBackward = 3; // IN2
const int motorRightForward = 6; // IN3
const int motorRightBackward = 5; // IN4

// Enable pins for PWM control
const int motorEnableLeft = 7;   // ENA
const int motorEnableRight = 2;  // ENB


// Minimum speed threshold to avoid motor stalling
const int minSpeedThreshold = 130;  // Motors won't run below this value

// Maximum and base motor speed settings
const int maxSpeed = 200;   // Maximum motor speed (out of 255)
int baseSpeed = 150;        // Adjusted base speed to avoid stalling

// PID control variables
float Kp = 2.0;
float Kd = 1.3;
float Ki = 0.1;

void setup() {
  // Initialize motor pins as outputs
  pinMode(motorLeftForward, OUTPUT);
  pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT);
  pinMode(motorRightBackward, OUTPUT);
  pinMode(motorEnableLeft, OUTPUT);
  pinMode(motorEnableRight, OUTPUT);

  // Initialize sensor pins as inputs
  pinMode(leftSensor, INPUT);
  pinMode(rightSensor, INPUT);

  // Begin serial communication (for debugging)
  Serial.begin(9600);

  // Set initial motor speed
  analogWrite(motorEnableLeft, baseSpeed);
  analogWrite(motorEnableRight, baseSpeed);
}

void loop() {
  // Read sensor values
  int leftValue = digitalRead(leftSensor);
  int rightValue = digitalRead(rightSensor);

  // PID-based line following logic
  int error = getError(leftValue, rightValue);
  float motorAdjustment = calculatePID(error);

  // Adjust the base speed depending on curve or straight
  if (leftValue != rightValue) {
    // Lower base speed for turns
    baseSpeed = 130;  // Lower speed in turns but not below minSpeedThreshold
  } else {
    // On a straight line, use a faster base speed
    baseSpeed = 150;  // Speed up on straight paths
  }

  // Calculate motor speeds based on PID adjustment
  int leftSpeed = baseSpeed - motorAdjustment;  // Left motor slows on right turns
  int rightSpeed = baseSpeed + motorAdjustment; // Right motor slows on left turns

  // Constrain motor speeds to ensure they are above the minimum threshold
  leftSpeed = constrain(leftSpeed, minSpeedThreshold, maxSpeed);
  rightSpeed = constrain(rightSpeed, minSpeedThreshold, maxSpeed);

  // Stop the robot if no line is detected by both sensors
  if (leftValue == HIGH && rightValue == HIGH) {
    // No line detected, stop the robot
    Serial.println("No line detected. Stopping.");
    stopMoving();
  } else {
    // Move the robot based on PID calculations
    setMotorSpeed(leftSpeed, rightSpeed);
    moveForward();
  }

  delay(50);  // Small delay for stability
}

// Function to calculate the error based on sensor values
int getError(int leftValue, int rightValue) {
  if (leftValue == LOW && rightValue == HIGH) {
    return 1;  // Robot needs to turn right
  } 
  else if (leftValue == HIGH && rightValue == LOW) {
    return -1;   // Robot needs to turn left
  } 
  else if (leftValue == LOW && rightValue == LOW) {
    return 0;   // Robot is on the line, no error
  } 
  else {
    return 0;   // No valid reading
  }
}

// Function to calculate the PID control
float calculatePID(int error) {
  static float previousError = 0;
  static float integral = 0;
  float derivative = error - previousError;

  // PID calculation
  float output = Kp * error + Kd * derivative + Ki * integral;

  // Update previous error for the next iteration
  previousError = error;
  
  return output;
}

// Function to move forward
void moveForward() {
  setMotors(HIGH, LOW, HIGH, LOW); // Move both motors forward
}

// Function to stop the robot
void stopMoving() {
  setMotors(LOW, LOW, LOW, LOW);  // Stop both motors
}

// Helper function to control motor directions
void setMotors(int leftFwd, int leftBwd, int rightFwd, int rightBwd) {
  digitalWrite(motorLeftForward, leftFwd);
  digitalWrite(motorLeftBackward, leftBwd);
  digitalWrite(motorRightForward, rightFwd);
  digitalWrite(motorRightBackward, rightBwd);
}

// Function to control motor speed via PWM
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  analogWrite(motorEnableLeft, leftSpeed);   // Speed range: 0-255
  analogWrite(motorEnableRight, rightSpeed); // Speed range: 0-255
}
