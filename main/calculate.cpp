#include "calculate.hpp"
#include <stdlib.h>
#include "pwm.hpp"

#include <Arduino.h>


int calculateForce(int targetAngle, int actualAngle) {
  return abs(targetAngle - actualAngle);
}

int potToAngle(int potValue) {
  int mapped = map(potValue, 100, 4095, SERVOMIN, SERVOMAX);
  return (mapped >= SERVOMIN) ? (mapped <= SERVOMAX) ? mapped : SERVOMAX : SERVOMIN;
}