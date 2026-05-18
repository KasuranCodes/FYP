#include "pwm.hpp"

#include <Arduino.h>


void Servo::attach(int pin, int channel, int freq, int resolution) {
  _channel = channel;
  _pin = pin;
  if(channel > 15) channel = 15;
  ledcAttach(pin, freq, resolution);
  ledcWrite(pin, FIRSTDUTY);
}

void Servo::write(int value) {
  if(value < SERVOMIN) value = SERVOMIN;
  if(value > SERVOMAX) value = SERVOMAX;
  int servoValue = (value - SERVOMIN) * (DUTYCYLEMAX - DUTYCYLEMIN) / (SERVOMAX - SERVOMIN) + DUTYCYLEMIN; // mapping to SERVOMIN-SERVOMAX values from DUTYCYLEMIN-DUTYCYLEMAX values
  ledcWrite(_pin, servoValue);
}

void Servo::writeMicroseconds(int value) {
  if (value < 0) value = 0;
  if (value > 3000) value = 3000;
  value = map(value, 0, 3000, SERVOMIN, SERVOMAX);
  this->write(value);
}


int Servo::read() {
  int dutyCycle = ledcRead(_pin);
  int newDutyCycle = map(dutyCycle, DUTYCYLEMIN, DUTYCYLEMAX, SERVOMIN, SERVOMAX);
  if(newDutyCycle % 45 == 0){
    return newDutyCycle;
  } else {
    return newDutyCycle + 1;
  }
}

int Servo::readMicroseconds() {
  this->read();
}
