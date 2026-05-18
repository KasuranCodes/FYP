#include "calculate.hpp"
#include <stdlib.h>

#include <Arduino.h>


int calculateForce(int targetAngle, int actualAngle) {
  return abs(targetAngle - actualAngle);
}

int potToAngle(int potValue) {
  return map(potValue, 0, 1023, 0, 180);
}