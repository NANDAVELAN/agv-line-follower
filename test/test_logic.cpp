// Unit tests for agv_logic.h. Run on a PC: g++ -std=c++17 -I../agv test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#include "agv_logic.h"

int main() {
  // Line error: sign says which way to steer; when lost, keep turning toward the last side, harder.
  assert(lineError(true, true, 0) == 0);
  assert(lineError(true, false, 0) == 1);
  assert(lineError(false, true, 0) == -1);
  assert(lineError(false, false, 1) == 2);
  assert(lineError(false, false, -1) == -2);
  assert(lineError(false, false, 0) == 0);

  // PID: proportional, derivative on the first step, integral that accumulates and is capped.
  Pid pid(60, 2, 40, 20);
  assert(std::fabs(pid.update(1) - (60 + 2 + 40)) < 1e-4);  // P=60, I=2*1, D=40*(1-0)
  assert(std::fabs(pid.update(1) - (60 + 4 + 0)) < 1e-4);   // integral now 2, no change in error
  for (int i = 0; i < 100; i++) pid.update(1);
  assert(std::fabs(pid.integral - 20) < 1e-4);               // capped
  pid.reset();
  assert(pid.integral == 0 && pid.previousError == 0);

  // Wheel speeds: positive correction turns left (left slower), clamped to 0..max.
  int left, right;
  wheelSpeeds(150, 50, 220, left, right);
  assert(left == 100 && right == 200);
  wheelSpeeds(150, -200, 220, left, right);
  assert(left == 220 && right == 0);

  // Colour: shortest pulse wins only when clearly shorter than both others.
  assert(dominantColour(50, 120, 110, 0.8) == COLOUR_RED);
  assert(dominantColour(130, 60, 100, 0.8) == COLOUR_GREEN);
  assert(dominantColour(100, 100, 40, 0.8) == COLOUR_BLUE);
  assert(dominantColour(100, 105, 95, 0.8) == COLOUR_NONE);  // white or black floor
  assert(dominantColour(0, 50, 50, 0.8) == COLOUR_NONE);     // sensor timeout

  std::puts("All logic tests passed.");
  return 0;
}
