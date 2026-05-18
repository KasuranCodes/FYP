/*
*****************************************************************************
@file         pwm.hpp
@brief        This is the Header file for my implementation of the servo
              motor library for the ESP32. 
*****************************************************************************
*/
#ifndef _PWM_H
#define _PWM_H

#include <Arduino.h>


#define DELAYMS 2000

#define PWMFREQ 50
#define PWMCHANNEL 0
#define PWMRESOLUTION 12
#define FIRSTDUTY 0

#define SERVOMIN 0
#define SERVOMAX 180
#define DUTYCYLEMIN 97
#define DUTYCYLEMAX 521

#define SERVO360MIN 0
#define SERVO360MAX 360

#define ESCDUTYCYLEMIN 205
#define ESCDUTYCYLEMAX 409
#define ESCMIN 0
#define ESCMAX 255

class Servo {
public:
  void attach(int pin, int channel = PWMCHANNEL, int freq = PWMFREQ, int resolution = PWMRESOLUTION);
  void write(int value);
  void writeMicroseconds(int value);
  int read();
  int readMicroseconds();
private:
  int _channel;
  int _pin;
};

class ESC {
public:
  void attach(int pin, int channel = PWMCHANNEL, int freq = PWMFREQ, int resolution = PWMRESOLUTION);
  void write(int value);
private:
  int _channel;
};

#endif /* _PWM_H_ */
