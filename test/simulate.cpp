// Runs the real agv.ino on a PC against fake sensors and checks what the motors do.
// g++ -std=c++17 -I../agv simulate.cpp -o simulate && ./simulate
#include <cassert>
#include <cstdio>
#include <cstdint>

// ---- Minimal fake Arduino ----
const int HIGH = 1, LOW = 0, INPUT = 0, OUTPUT = 1;
const int A0 = 14, A1 = 15, A2 = 16, A3 = 17, A4 = 18, A5 = 19;

static unsigned long fakeMillis = 0;
static int pinValue[32];
static int pwm[32];

// Scenario inputs
static bool leftOnLine = true, rightOnLine = true;
static long obstacleCm = 0;  // 0 = nothing in front
static unsigned long colourPulse[3] = {100, 100, 100};  // red, green, blue: shorter = stronger

void pinMode(int, int) {}
void digitalWrite(int pin, int v) { pinValue[pin] = v; }
void analogWrite(int pin, int v) { pwm[pin] = v; }
void delay(unsigned long ms) { fakeMillis += ms; }
void delayMicroseconds(unsigned int) {}
unsigned long millis() { return fakeMillis; }
int digitalRead(int pin) {
  if (pin == 8) return leftOnLine ? LOW : HIGH;
  if (pin == 9) return rightOnLine ? LOW : HIGH;
  return LOW;
}
unsigned long pulseIn(int pin, int, unsigned long) {
  if (pin == 12) return obstacleCm ? (unsigned long)(obstacleCm * 2 / 0.034) : 0;
  if (pin == 13) {
    int s2 = pinValue[15], s3 = pinValue[14];  // S2 = A1, S3 = A0
    if (!s2 && !s3) return colourPulse[0];
    if (s2 && s3) return colourPulse[1];
    return colourPulse[2];
  }
  return 0;
}
struct FakeSerial {
  void begin(long) {}
  template <typename T> void print(T) {}
  template <typename T> void println(T) {}
} Serial;

// The Arduino IDE generates these prototypes automatically; plain g++ needs them spelled out.
#include "agv_logic.h"
void drive(int, int);
void stopMotors();
long readDistanceCm();
unsigned long readChannel(int, int);
Colour readColour();
void report(const char *, bool, bool, long, Colour, int, int);

#include "agv.ino"

// ---- Scenarios ----
static int L() { return pwm[10]; }  // ENA
static int R() { return pwm[5]; }   // ENB
static bool forward() { return pinValue[3] == HIGH && pinValue[7] == HIGH; }

static void reset() {
  leftOnLine = rightOnLine = true;
  obstacleCm = 0;
  colourPulse[0] = colourPulse[1] = colourPulse[2] = 100;
  pid.reset();
  lastError = 0;
  lineSeenAt = millis();
}

static void run(int cycles) { for (int i = 0; i < cycles; i++) loop(); }

int main() {
  setup();

  reset(); run(5);
  std::printf("on the line:        L=%d R=%d\n", L(), R());
  assert(forward() && L() == NORMAL_SPEED && R() == NORMAL_SPEED);

  reset(); leftOnLine = true; rightOnLine = false; run(3);
  std::printf("line on the left:   L=%d R=%d\n", L(), R());
  assert(forward() && R() > L());

  reset(); leftOnLine = false; rightOnLine = true; run(3);
  std::printf("line on the right:  L=%d R=%d\n", L(), R());
  assert(forward() && L() > R());

  reset(); leftOnLine = true; rightOnLine = false; run(2);
  leftOnLine = rightOnLine = false; run(5);  // 5 cycles is well under LOST_LINE_STOP_MS
  std::printf("lost, last left:    L=%d R=%d (keeps turning left)\n", L(), R());
  assert(forward() && R() > L());
  run(80);  // well past LOST_LINE_STOP_MS
  std::printf("lost too long:      L=%d R=%d\n", L(), R());
  assert(L() == 0 && R() == 0 && !forward());

  reset(); obstacleCm = 10; run(2);
  std::printf("obstacle at 10 cm:  L=%d R=%d\n", L(), R());
  assert(L() == 0 && R() == 0 && !forward());

  reset(); obstacleCm = 40; run(3);
  std::printf("obstacle at 40 cm:  L=%d R=%d\n", L(), R());
  assert(forward() && L() == NORMAL_SPEED);

  reset(); leftOnLine = rightOnLine = false; colourPulse[0] = 40; run(3);
  std::printf("red patch:          L=%d R=%d\n", L(), R());
  assert(forward() && L() == NORMAL_SPEED && R() == NORMAL_SPEED);

  reset(); colourPulse[1] = 40; run(3);
  std::printf("green zone:         L=%d R=%d\n", L(), R());
  assert(forward() && L() == SLOW_SPEED && R() == SLOW_SPEED);

  reset(); colourPulse[1] = 40; leftOnLine = true; rightOnLine = false; run(3);
  std::printf("green, line left:   L=%d R=%d (PID still steers)\n", L(), R());
  assert(forward() && R() > L());

  std::puts("All simulation scenarios passed.");
  return 0;
}
