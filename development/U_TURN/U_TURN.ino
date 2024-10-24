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

// TCS3200 Color Sensor Pins
const int s0 = A5; // S0 pin of TCS3200 (changed to analog)
const int s1 = A4; // S1 pin of TCS3200 (changed to analog)
const int s2 = A1; // S2 pin of TCS3200 (changed to analog)
const int s3 = A0; // S3 pin of TCS3200 (changed to analog)
const int outPin = 13; // OUT pin of TCS3200 (kept as digital)

// Maximum and base motor speed settings
const int maxSpeed = 200;   // Maximum motor speed (out of 255)
const int baseSpeed = 130;  // Base motor speed for moving forward

// Variable for obstacle detection threshold
const int obstacleDistanceThreshold = 15;  // Stop if obstacle is within 15 cm

// Variables for color sensor readings
int redValue = 0;
int greenValue = 0;
int blueValue = 0;

// Timer for obstacle detection
unsigned long lastCheckTime = 0;  // Time for the last sensor check
const int checkInterval = 10;     // Check every 10 milliseconds (adjust as needed)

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

  // Initialize color sensor pins
  pinMode(s0, OUTPUT);
  pinMode(s1, OUTPUT);
  pinMode(s2, OUTPUT);
  pinMode(s3, OUTPUT);
  pinMode(outPin, INPUT);

  // Configure color sensor to set scaling (S0 and S1 control frequency scaling)
  digitalWrite(s0, HIGH); // Output frequency scaling at 100%
  digitalWrite(s1, LOW);

  // Begin serial communication (for debugging)
  Serial.begin(9600);
  
  // Set initial motor speed
  analogWrite(motorEnableLeft, baseSpeed);
  analogWrite(motorEnableRight, baseSpeed);
}

void loop() {
  unsigned long currentTime = millis();

  // Read sensor values
  int leftValue = digitalRead(leftSensor);
  int rightValue = digitalRead(rightSensor);

  // Check obstacle distance every `checkInterval` milliseconds
  if (currentTime - lastCheckTime >= checkInterval) {
    long distance = readUltrasonicDistance();

    // Debugging information
    Serial.print("Left: ");
    Serial.print(leftValue);
    Serial.print(" | Right: ");
    Serial.print(rightValue);
    Serial.print(" | Distance: ");
    Serial.print(distance);
    Serial.print(" cm");
    Serial.print(" | Red: ");
    Serial.print(redValue);
    Serial.print(" | Green: ");
    Serial.print(greenValue);
    Serial.print(" | Blue: ");
    Serial.println(blueValue);

    // Check for obstacles
    if (distance > 0 && distance < obstacleDistanceThreshold) {
      // Stop the robot if an obstacle is too close
      Serial.println("Obstacle detected! Stopping.");
      stopMoving();
    } 
    else if (blueValue < greenValue && blueValue < redValue) {
      // Move forward if blue color is detected
      moveForward();
    }
    else if (greenValue < blueValue && greenValue < redValue) {
      // Perform action if green color is detected
      Serial.println("Green detected! Slowing down.");
      moveForwardSlow();  // Slow down the robot
    }
    else if (redValue < greenValue && redValue < blueValue) {
      // Perform U-turn if red color is detected
      Serial.println("Red detected! Performing U-turn.");
      performUTurn();  // Perform U-turn
    }
    else {
      // Line following logic
      if (leftValue == LOW && rightValue == LOW) {
        // Both sensors detect black line - Move forward
        Serial.println("Moving forward.");
        moveForward();
      } 
      else if (leftValue == LOW && rightValue == HIGH) {
        // Left sensor on line, right sensor off line - Turn right
        Serial.println("Turning right.");
        turnRight();
      } 
      else if (leftValue == HIGH && rightValue == LOW) {
        // Right sensor on line, left sensor off line - Turn left
        Serial.println("Turning left.");
        turnLeft();
      } 
      else {
        // If both sensors are off the line - Stop or adjust
        Serial.println("No line detected. Stopping.");
        stopMoving();
      }
    }

    lastCheckTime = currentTime;  // Update the last check time
  }

  // Other code like color sensor reading
  readColor();

  delay(50);  // Small delay for stability
}

// Function to read the distance using the ultrasonic sensor
long readUltrasonicDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 10000); // Timeout at 10ms
  long distance = duration * 0.034 / 2;         // Convert to distance in cm

  return distance;
}

// Function to stop the robot
void stopMoving() {
  // Stop both motors
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
}

// Function to move the robot forward
void moveForward() {
  // Move forward by setting the motors to rotate forward
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(motorEnableLeft, baseSpeed); // Control speed with PWM
  analogWrite(motorEnableRight, baseSpeed);
}

// Function to move the robot forward slowly
void moveForwardSlow() {
  // Move forward slowly by reducing motor speed
  int slowSpeed = baseSpeed / 2;
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(motorEnableLeft, slowSpeed);
  analogWrite(motorEnableRight, slowSpeed);
}

// Function to turn the robot to the right
void turnRight() {
  // Turn right by moving the left motor forward and stopping the right motor
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(motorEnableLeft, maxSpeed);
  analogWrite(motorEnableRight, 0);
}

// Function to turn the robot to the left
void turnLeft() {
  // Turn left by moving the right motor forward and stopping the left motor
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
  analogWrite(motorEnableLeft, 0);
  analogWrite(motorEnableRight, maxSpeed);
}

// Function to read color using the TCS3200 sensor with analog control pins
void readColor() {
  // Set to read red color
  digitalWrite(s2, LOW);
  digitalWrite(s3, LOW);
  delay(10); // Allow the sensor to settle
  redValue = pulseIn(outPin, LOW);

  // Set to read green color
  digitalWrite(s2, HIGH);
  digitalWrite(s3, HIGH);
  delay(10);
  greenValue = pulseIn(outPin, LOW);

  // Set to read blue color
  digitalWrite(s2, LOW);
  digitalWrite(s3, HIGH);
  delay(10);
  blueValue = pulseIn(outPin, LOW);
}

// Function to perform a U-turn
void performUTurn() {
  Serial.println("Executing U-turn...");

  // Reverse one motor and move the other forward for a U-turn
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);

  // Run motors at base speed for 1 second to perform the U-turn
  analogWrite(motorEnableLeft, baseSpeed);
  analogWrite(motorEnableRight, baseSpeed);
  delay(1000);  // Adjust delay for the desired U-turn angle

  // Stop the motors after the U-turn
  stopMoving();
}
