// Pin assignments for IR sensors
const int leftSensor = 8;  // Left IR sensor
const int rightSensor = 9; // Right IR sensor

// Pin assignments for motor driver
const int motorLeftForward = 3;  // IN1
const int motorLeftBackward = 4; // IN2
const int motorRightForward = 5; // IN3
const int motorRightBackward = 6; // IN4

// Enable pins for PWM control
const int motorEnableLeft = 2;   // ENA
const int motorEnableRight = 7; // ENB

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
  
  // Set initial motor speed (100 out of 255 max speed)
  analogWrite(motorEnableLeft, 130);
  analogWrite(motorEnableRight, 130);
}

void loop() {
  // Read sensor values
  int leftValue = digitalRead(leftSensor);
  int rightValue = digitalRead(rightSensor);

  // Debugging information
  Serial.print("Left: ");
  Serial.print(leftValue);
  Serial.print(" | Right: ");
  Serial.println(rightValue);

  // Logic for line following
  if (leftValue == LOW && rightValue == LOW) {
    // Both sensors detect black line - Move forward
    moveForward();
  } 
  else if (leftValue == LOW && rightValue == HIGH) {
    // Left sensor on line, right sensor off line - Turn right
    turnLeft();
  } 
  else if (leftValue == HIGH && rightValue == LOW) {
    // Right sensor on line, left sensor off line - Turn left
    turnRight();
  } 
  else {
    // If both sensors are off the line - Stop or adjust
    stopMoving();
  }
  
  delay(100); // Small delay for stability
}

// Function to move forward
void moveForward() {
  setMotors(HIGH, LOW, HIGH, LOW); // Move both motors forward
}

// Function to turn right
void turnRight() {
  Serial.println("Turning Right");  // Added serial command for debugging
  setMotors(HIGH, LOW, LOW, LOW);   // Left motor forward, right motor stop
}

// Function to turn left
void turnLeft() {
  Serial.println("Turning Left");   // Added serial command for debugging
  setMotors(LOW, LOW, HIGH, LOW);   // Right motor forward, left motor stop
}

// Function to stop the robot
void stopMoving() {
  setMotors(LOW, LOW, LOW, LOW);    // Stop both motors
}

// Helper function to control motor directions
void setMotors(int leftFwd, int leftBwd, int rightFwd, int rightBwd) {
  digitalWrite(motorLeftForward, leftFwd);
  digitalWrite(motorLeftBackward, leftBwd);
  digitalWrite(motorRightForward, rightFwd);
  digitalWrite(motorRightBackward, rightBwd);
}

// Function to control motor speed via PWM (optional for dynamic speed control)
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  analogWrite(motorEnableLeft, leftSpeed);   // Speed range: 0-255
  analogWrite(motorEnableRight, rightSpeed); // Speed range: 0-255
}
