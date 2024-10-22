// Pin assignments for motor control
const int motorLeftForward = 3;  // IN1
const int motorLeftBackward = 4; // IN2
const int motorRightForward = 5; // IN3 2 
const int motorRightBackward = 6; // IN4 7

// Enable pins for PWM control
const int motorEnableLeft = 2;   // ENA
const int motorEnableRight = 7;

// Ultrasonic sensor pins
const int trigPin = 11; // Trigger pin of the ultrasonic sensor
const int echoPin = 12; // Echo pin of the ultrasonic sensor

void setup() {
  // Set motor control pins as outputs
  pinMode(motorLeftForward, OUTPUT);
  pinMode(motorLeftBackward, OUTPUT);
  pinMode(motorRightForward, OUTPUT);
  pinMode(motorRightBackward, OUTPUT);
  
  // Set motor enable pins as outputs
  pinMode(motorEnableLeft, OUTPUT);
  pinMode(motorEnableRight, OUTPUT);

  // Set ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Set motor speed (255 = full speed)
  analogWrite(motorEnableLeft, 255);
  analogWrite(motorEnableRight, 150);

  // Start serial communication for debugging
  Serial.begin(9600);
}

void loop() {
  // Check distance from ultrasonic sensor
  long distance = getDistance();

  // Move forward only if there is no obstacle within 20 cm
  if (distance > 20) {
    Serial.println("No obstacle, moving forward");
    moveForward();
  } else {
    Serial.println("Obstacle detected, stopping");
    stopMotors();
  }

  delay(100); // Short delay to prevent sensor from triggering too rapidly
}

// Function to run both motors forward
void moveForward() {
  digitalWrite(motorLeftForward, HIGH);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, HIGH);
  digitalWrite(motorRightBackward, LOW);
}

// Function to stop both motors
void stopMotors() {
  digitalWrite(motorLeftForward, LOW);
  digitalWrite(motorLeftBackward, LOW);
  digitalWrite(motorRightForward, LOW);
  digitalWrite(motorRightBackward, LOW);
}

// Function to get the distance from the ultrasonic sensor
long getDistance() {
  // Send a 10us HIGH pulse to the trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the duration of the echo pulse
  long duration = pulseIn(echoPin, HIGH);

  // Calculate the distance (in cm)
  long distance = duration * 0.034 / 2;

  return distance;
}