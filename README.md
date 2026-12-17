# AGV: Line-Following Robot

An Arduino Uno automated guided vehicle that follows a black line with PID control, stops for obstacles and reacts to coloured markers on the track. It drives two DC motors through an L298N driver with PWM speed control.

## Final robot: [`agv/agv.ino`](agv/agv.ino)

Every cycle (every 30 to 60 ms) the robot reads all its sensors and acts on the first rule that applies:

| Priority | Condition | Action |
|---|---|---|
| 1 | Obstacle closer than 15 cm (ultrasonic) | Stop |
| 2 | **Red** patch under the colour sensor | Drive straight across it at normal speed |
| 3 | **Green** zone | Keep following the line with PID, at slow speed |
| 4 | Otherwise | Follow the line with PID at normal speed |
| 5 | Line lost for more than 1 second | Stop |

### PID line following

The two IR sensors give an error: **+1** when only the left sensor sees the line, **-1** when only the right one does, **0** when both do. When neither does, the error becomes **±2** toward the side the line was last seen on, so the robot turns harder to find it again.

The PID controller turns that error into a speed correction: `correction = Kp·error + Ki·∑error + Kd·Δerror`. The correction is subtracted from the left wheel and added to the right (`left = base − correction`, `right = base + correction`), so the robot steers smoothly instead of switching a wheel on and off. The integral is capped so it cannot build up while the robot is stopped.

Starting gains are **Kp 60, Ki 2, Kd 40**, in PWM steps per unit of error. To tune on your track: raise Kp until the robot wobbles, raise Kd until the wobble settles, and add Ki only if it drifts to one side.

The decision logic is in [`agv/agv_logic.h`](agv/agv_logic.h), separate from the pin handling, so it can be tested on a PC.

### Hardware

| Part | Pins |
|---|---|
| Arduino Uno | |
| 2 × IR line sensors (LOW over the black line) | Left D8, right D9 |
| L298N motor driver | IN1 D3, IN2 D4, IN3 D7, IN4 D6; **ENA D10, ENB D5** (speed, must be PWM pins) |
| HC-SR04 ultrasonic sensor | Trig D11, Echo D12 |
| TCS3200 colour sensor | S0 A5, S1 A4, S2 A1, S3 A0, OUT D13 |
| 2 × DC geared motors, chassis, battery pack | |

On the Uno only pins 3, 5, 6, 9, 10 and 11 can output PWM, and PID needs PWM to vary the wheel speeds. The earlier sketches used D2 and D7 for ENA and ENB, which on an Uno switch the motors only fully on or off. Compared with the [February version](development/PID__CO__LOUR), three wires move: **ENA D2 → D10, ENB D7 → D5, IN3 D5 → D7**.

### Upload

Open `agv/agv.ino` in the Arduino IDE (it picks up `agv_logic.h` from the same folder), choose **Arduino Uno** and your port, and upload. No extra libraries are needed. Open the serial monitor at 9600 baud to see what the robot decides about twice a second.

### Tests

The logic is tested on a PC, and a simulation runs the real `agv.ino` against fake sensors and checks the motor outputs for each case above (straight, steering both ways, line lost, obstacle, red, green):

```bash
cd test
g++ -std=c++17 -I../agv test_logic.cpp -o test_logic && ./test_logic
g++ -std=c++17 -I../agv simulate.cpp -o simulate && ./simulate
```

## How it got here: [`development/`](development)

The sketches I wrote while building the robot, oldest first. The git history has one commit per sketch, dated when it was written. The final sketch combines the PID steering from `PIDALGO_LINEFOLLOWERROBOT` with the sensors from `PID__CO__LOUR`.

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
| [`PID__CO__LOUR`](development/PID__CO__LOUR) | February 2025: line following with ultrasonic obstacle stop and TCS3200 colour markers, steering by switching wheels on and off |

The QTR sketches need the **QTRSensors** library by Pololu, and `PID_Line_Follower` also needs the **L298N** library. Install both from the Arduino Library Manager.

## Limitations

- With only two IR sensors, the error has five values (−2 to +2), so the steering is smoother than on/off but coarser than with a sensor array like the QTR sketches use.
- The colour markers compare raw TCS3200 readings and work best under steady lighting. Adjust `COLOUR_MARGIN` if markers are missed or the floor is mistaken for a colour.
