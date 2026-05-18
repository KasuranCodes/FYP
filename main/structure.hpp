#ifndef STRUCTURE_H
#define STRUCTURE_H

#include <Arduino.h>
#include "pwm.hpp"
#include "pins.hpp"

typedef enum HandState {
	IDLE,
	MOVING_TO_TARGET,
	CHECK_FORCE,
	REVERSING,
} State;


typedef struct StructMotorData {
	unsigned int lastTick;
	Servo servos[NUM_MOTORS];
	int motors[NUM_MOTORS];
	int lastAngles[NUM_MOTORS];
	int waittime;
	State lastState;
	
} StateData;


State stateMachine(State currentState, StateData *motorData);

#endif // STRUCTURE_H
