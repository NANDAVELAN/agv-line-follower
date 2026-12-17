// Decision logic for the AGV. No Arduino calls here, so it can be unit tested on a PC (see test/).
#pragma once

// Error from two IR sensors, where true means "this sensor sees the black line".
//   +1: only the left sensor sees the line, so steer left.
//   -1: only the right sensor sees the line, so steer right.
//    0: both see it, so go straight.
// When neither sees it, keep turning harder (2x) toward the side it was last seen on.
inline int lineError(bool leftOnLine, bool rightOnLine, int lastError) {
  if (leftOnLine && rightOnLine) return 0;
  if (leftOnLine) return 1;
  if (rightOnLine) return -1;
  if (lastError > 0) return 2;
  if (lastError < 0) return -2;
  return 0;
}

// PID controller. The output is a speed correction in PWM steps (0-255 scale).
struct Pid {
  float kp, ki, kd;
  float integralLimit;  // caps the integral so it cannot wind up while the robot is stopped or lost
  float integral;
  float previousError;

  Pid(float p, float i, float d, float limit)
    : kp(p), ki(i), kd(d), integralLimit(limit), integral(0), previousError(0) {}

  float update(float error) {
    integral += error;
    if (integral > integralLimit) integral = integralLimit;
    if (integral < -integralLimit) integral = -integralLimit;
    float derivative = error - previousError;
    previousError = error;
    return kp * error + ki * integral + kd * derivative;
  }

  void reset() {
    integral = 0;
    previousError = 0;
  }
};

inline int clampSpeed(float value, int maxSpeed) {
  if (value < 0) return 0;
  if (value > maxSpeed) return maxSpeed;
  return (int)value;
}

// A positive correction slows the left wheel and speeds up the right one, turning the robot left.
inline void wheelSpeeds(int baseSpeed, float correction, int maxSpeed, int &left, int &right) {
  left = clampSpeed(baseSpeed - correction, maxSpeed);
  right = clampSpeed(baseSpeed + correction, maxSpeed);
}

enum Colour { COLOUR_NONE, COLOUR_RED, COLOUR_GREEN, COLOUR_BLUE };

// The TCS3200 outputs a shorter pulse for a stronger colour. A colour counts only when its pulse
// is clearly shorter than both others (below `margin` times the smaller of them), so a black or
// white floor reads as no colour. A reading of 0 means the sensor timed out.
inline Colour dominantColour(unsigned long red, unsigned long green, unsigned long blue, float margin) {
  if (red == 0 || green == 0 || blue == 0) return COLOUR_NONE;
  if (red < margin * (green < blue ? green : blue)) return COLOUR_RED;
  if (green < margin * (red < blue ? red : blue)) return COLOUR_GREEN;
  if (blue < margin * (red < green ? red : green)) return COLOUR_BLUE;
  return COLOUR_NONE;
}
