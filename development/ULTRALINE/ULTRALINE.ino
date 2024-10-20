// Pin assignments for IR sensors
const int leftSensor = 8;  // Left IR sensor
const int rightSensor = 9; // Right IR sensor

// Pin assignments for motor driver
const int motorLeftForward = 4;  // IN1
const int motorLeftBackward = 3; // IN2
const int motorRightForward = 6; // IN3
const int motorRightBackward = 5; // IN4

// Enable pins for PWM control
const int motorEnableLeft = 2;   // ENA
const int motorEnableRight = 7;  // ENB

// Pin assignments for ultrasonic sensor
const int trigPin = 11;          // Trigger pin for ultrasonic sensor
const int echoPin = 12;          // Echo pin for ultrasonic sensor

// Variable for obstacle detection threshold
const int obstacleDistanceThreshold = 15;  // Stop if obstacle is within 15 cm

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
  
  // Initialize ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Begin serial communication (for debugging)
  Serial.begin(9600);
  
  // Set initial motor speed (130 out of 255 max speed)
  analogWrite(motorEnableLeft, 130);
  analogWrite(motorEnableRight, 130);
}

void loop() {
  // Read sensor values
  int leftValue = digitalRead(leftSensor);
  int rightValue = digitalRead(rightSensor);

  // Read distance from ultrasonic sensor
  long distance = readUltrasonicDistance();

  // Debugging information
  Serial.print("Left: ");
  Serial.print(leftValue);
  Serial.print(" | Right: ");
  Serial.print(rightValue);
  Serial.print(" | Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Check for obstacles
  if (distance < obstacleDistanceThreshold) {
    // Stop the robot if an obstacle is too close
    Serial.println("Obstacle detected! Stopping.");
    stopMoving();
  } 
  else {
    // Logic for line following
    if (leftValue == LOW && rightValue == LOW) {
      // Both sensors detect black line - Move forward
      moveForward();
    } 
    else if (leftValue == LOW && rightValue == HIGH) {
      // Left sensor on line, right sensor off line - Turn right
      turnRight();
    } 
    else if (leftValue == HIGH && rightValue == LOW) {
      // Right sensor on line, left sensor off line - Turn left
      turnLeft();
    } 
    else {
      // If both sensors are off the line - Stop or adjust
      stopMoving();
    }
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

// Function to read the distance from the ultrasonic sensor
long readUltrasonicDistance() {
  // Send a 10us pulse to trigger the ultrasonic sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the echo time and convert it to distance in cm
  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;  // Speed of sound = 0.034 cm/us

  return distance;
}