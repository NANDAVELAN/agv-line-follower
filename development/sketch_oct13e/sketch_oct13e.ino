#define IR_SENSOR_RIGHT 11  // Right IR sensor
#define IR_SENSOR_LEFT 12   // Left IR sensor
#define MOTOR_SPEED 200     // Maximum motor speed

// Right motor pins
int enableRightMotor = 6;
int rightMotorPin1 = 7;
int rightMotorPin2 = 8;

// Left motor pins
int enableLeftMotor = 5;
int leftMotorPin1 = 9;
int leftMotorPin2 = 10;

void setup()
{
  // Adjust PWM frequency for pins 5 and 6 to 7812.5 Hz
  TCCR0B = TCCR0B & B11111000 | B00000010;  // Change prescaler to 8 (7812.5 Hz)

  // Initialize motor pins
  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  // Initialize IR sensor pins
  pinMode(IR_SENSOR_RIGHT, INPUT);
  pinMode(IR_SENSOR_LEFT, INPUT);

  // Initialize Serial Monitor
  Serial.begin(9600);
  Serial.println("Robot Starting...");

  // Initially stop motors
  rotateMotor(0, 0);   
}

void loop()
{
  // Read IR sensor values (LOW = no black line, HIGH = black line detected)
  int rightIRSensorValue = digitalRead(IR_SENSOR_RIGHT);
  int leftIRSensorValue = digitalRead(IR_SENSOR_LEFT);

  // Display sensor values in Serial Monitor
  Serial.print("Left Sensor: ");
  Serial.print(leftIRSensorValue);
  Serial.print(" | Right Sensor: ");
  Serial.println(rightIRSensorValue);

  // Control the movement of the robot based on the sensor readings
  if (rightIRSensorValue == LOW && leftIRSensorValue == LOW)
  {
    // No black line detected, go straight
    Serial.println("Going Straight");
    rotateMotor(MOTOR_SPEED, MOTOR_SPEED);
  }
  else if (rightIRSensorValue == HIGH && leftIRSensorValue == LOW)
  {
    // Right sensor detects black line, turn right
    Serial.println("Turning Right");
    rotateMotor(-MOTOR_SPEED, MOTOR_SPEED); 
  }
  else if (rightIRSensorValue == LOW && leftIRSensorValue == HIGH)
  {
    // Left sensor detects black line, turn left
    Serial.println("Turning Left");
    rotateMotor(MOTOR_SPEED, -MOTOR_SPEED); 
  }
  else 
  {
    // Both sensors detect black line, stop the motors
    Serial.println("Stopping");
    rotateMotor(0, 0);
  }

  delay(100);  // Small delay for readability in Serial Monitor
}

// Function to control motor speed and direction
void rotateMotor(int rightMotorSpeed, int leftMotorSpeed)
{
  // Control right motor direction
  if (rightMotorSpeed < 0)
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);  // Reverse direction
  }
  else if (rightMotorSpeed > 0)
  {
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);   // Forward direction
  }
  else
  {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, LOW);   // Stop motor
  }

  // Control left motor direction
  if (leftMotorSpeed < 0)
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);  // Reverse direction
  }
  else if (leftMotorSpeed > 0)
  {
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);   // Forward direction
  }
  else 
  {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, LOW);   // Stop motor
  }

  // Set motor speeds
  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));    
}
