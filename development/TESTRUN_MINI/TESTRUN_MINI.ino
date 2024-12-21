// Pin assignments for motor control
const int motorLeftForward = 3;  // IN1
const int motorLeftBackward = 4; // IN2
const int motorRightForward = 5; // IN3 2 
const int motorRightBackward = 6; // IN4 7

// Enable pins for PWM control
const int motorEnableLeft = 2;   // ENA
const int motorEnableRight = 7;

void setup() {
  // Set motor control pins as outputs
  pinMode(motorLeftForward, OUTPUT);
  pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT);
  pinMode(motorRightBackward, OUTPUT);
  
  // Set motor enable pins as outputs
  pinMode(motorEnableLeft, OUTPUT);
  pinMode(motorEnableRight, OUTPUT);

  // Set motor speed (255 = full speed)
  analogWrite(motorEnableLeft, 255);
  analogWrite(motorEnableRight, 255);

  // Start serial communication for debugging (optional)
  Serial.begin(9600);
}

void loop() {
  // Run motors forward
  Serial.println("Running motors forward");
  moveForward();
  delay(5000); // Run for 2 seconds
  
  // Run motors backward
  Serial.println("Running motors backward");
  moveBackward();
  delay(2000); // Run for 2 seconds
  
  // Stop motors
  Serial.println("Stopping motors");
  stopMotors();
  delay(2000); // Stop for 2 seconds

  // Run only right motor
  Serial.println("Running only right motor");
  onlyRight();
  delay(2000); // Run for 2 seconds
  
  // Run only left motor
  Serial.println("Running only left motor");
  onlyLeft();
  delay(2000); // Run for 2 seconds
  
  // Stop motors
  Serial.println("Stopping motors");
  stopMotors();
  delay(2000); // Stop for 2 seconds
}

// Function to run both motors forward
void moveForward() {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
}

// Function to run both motors backward
void moveBackward() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, HIGH);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, HIGH);
}

// Function to stop both motors
void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
}

// Function to run only the right motor forward
void onlyRight() {
  digitalWrite(motorLeftForward, LOW);  // Left motor stopped
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH); // Right motor forward
  digitalWrite(motorRightBackward, LOW);
}

// Function to run only the left motor forward
void onlyLeft() {
  digitalWrite(motorLeftForward, HIGH);  // Left motor forward
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);  // Right motor stxopped
  digitalWrite(motorRightBackward, LOW);
}
