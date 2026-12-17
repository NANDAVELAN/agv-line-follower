# AGV: Line-Following Robot

An Arduino automated guided vehicle that follows a black line, stops for obstacles and changes its behaviour by the colour under it. It drives two DC motors through an L298N driver, with PWM speed control on each side.

## Final robot: [`agv/agv.ino`](agv/agv.ino)

Every 50 ms the robot reads all its sensors and acts on the first rule that applies:

| Priority | Condition | Action |
|---|---|---|
| 1 | Obstacle closer than 15 cm (ultrasonic) | Stop |
| 2 | Colour sensor sees mostly **red** | Drive forward at normal speed |
| 3 | Colour sensor sees mostly **green** | Drive forward at half speed |
| 4 | Both IR sensors on the line | Drive forward |
| 4 | Only one IR sensor on the line | Turn back towards the line: one wheel at full speed, the other stopped |
| 4 | Neither IR sensor on the line | Stop |

Sensor readings and the chosen action are printed to the serial monitor at 9600 baud.

### Hardware

| Part | Pins |
|---|---|
| Arduino Uno | |
| 2 × IR line sensors (LOW over the black line) | Left D8, right D9 |
| L298N motor driver | IN1–IN4 on D3, D4, D5, D6; ENA D2, ENB D7 |
| HC-SR04 ultrasonic sensor | Trig D11, Echo D12 |
| TCS3200 colour sensor | S0 A5, S1 A4, S2 A1, S3 A0, OUT D13 |
| 2 × DC geared motors, chassis, battery pack | |

On the Uno, D2 and D7 are not PWM pins, so `analogWrite` there turns the motors fully on (values of 128 or more) or off (below 128) rather than setting a speed. To get real speed control, move ENA and ENB to PWM pins; D10 is the only one still free in this wiring.

### Upload

Open `agv/agv.ino` in the Arduino IDE, choose your board and port, and upload. The final sketch needs no extra libraries.

## How it got here: [`development/`](development)

The sketches I wrote while building the robot, oldest first. The git history has one commit per sketch, dated when it was written.

| Sketch | What it tried |
|---|---|
| [`pidlfrcode`](development/pidlfrcode) | PID line following with an 8-sensor QTR reflectance array and a calibration button |
| [`PID_Line_Follower`](development/PID_Line_Follower) | PID with a 6-sensor QTR array, per-sensor thresholds and the L298N library |
| [`thresholdvalue`](development/thresholdvalue) | Prints raw IR readings to find the line and floor thresholds |
| [`pid_2`](development/pid_2) | Prints QTR sensor values and line position |
| [`sketch_oct13e`](development/sketch_oct13e) | Two-IR line following with serial debugging |
| [`ULTRALINE`](development/ULTRALINE) | Adds the ultrasonic sensor to stop for obstacles |
| [`PID_LINE`](development/PID_LINE) | Line following with obstacle stop and tuned speeds |
| [`PIDALGO_LINEFOLLOWERROBOT`](development/PIDALGO_LINEFOLLOWERROBOT) | PID steering from two IR sensors (Kp 2.0, Ki 0.1, Kd 1.3), slowing down in turns |
| [`video`](development/video) | Ultrasonic obstacle test |
| [`U_TURN`](development/U_TURN) | Adds the TCS3200 colour sensor |
| [`Line_following_robot`](development/Line_following_robot) | A minimal two-IR line follower |
| [`TESTRUN_MINI`](development/TESTRUN_MINI) | Motor test: forward, backward, each motor alone, and stop |
| [`linefollower`](development/linefollower) | Cleaned-up two-IR line follower |

The QTR sketches need the **QTRSensors** library by Pololu, and `PID_Line_Follower` also needs the **L298N** library. Install both from the Arduino Library Manager.

## Limitations

- `pulseIn` waits up to one second when the ultrasonic or colour sensor returns no pulse, and the robot keeps its last motion while it waits.
- The colour rules compare raw sensor readings and work best under steady lighting.
