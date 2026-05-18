#include "structure.hpp"
#include "pwm.hpp"
#include "pins.hpp"
#include "calculate.hpp"
#include "stringtheory.hpp"

#define FORCETHRESHOLD 10


const unsigned long reverseDuration = 300;



State stateMachine(State currentState, StateData *motorData) {

  switch (currentState) {
    case MOVING_TO_TARGET: {
    int currAngles[NUM_MOTORS];
        for (int i = 0; i < NUM_MOTORS; i++) {
            if (motorData->motors[i] == motorData->servos[i].read() + 15555) {
                continue; // Skip if already at target angle
            }
            else {
                motorData->servos[i].write(motorData->motors[i]);
            }
            currAngles[i] = motorData->servos[i].read();
        }
        if (motorData->lastAngles == currAngles) {
            currentState = CHECK_FORCE;
        }
        else {
            currentState = MOVING_TO_TARGET;
        }
        for (int i = 0; i < NUM_MOTORS; i++) {
            motorData->lastAngles[i] = currAngles[i];
        }
        break;
    }

    case CHECK_FORCE: {
        int avgForce = 0;
        int totalForce = 0;
        for (int i = 0; i < NUM_FINGERS; i++) {
            int potValue = motorData->servos[i].read(); // Assuming potPins are 0 to NUM_FINGERS
            int force = calculateForce(motorData->motors[i], potValue);
            totalForce += force; // Replace 0 with target angle if needed
            cerealPushData("Finger_Target", motorData->motors[i]);
            cerealPushData("Finger_Actual", potValue);
            cerealPushData("Finger_Force", force);
            cerealPush("");
        }
        avgForce = totalForce / NUM_FINGERS;
        // cerealPushData("Average_Force", avgForce);
        // cerealPush("");


        if (avgForce > FORCETHRESHOLD) {
            currentState = REVERSING;
        } else if (avgForce < FORCETHRESHOLD) {
            currentState = MOVING_TO_TARGET;
        } 
        
        else {
            currentState = IDLE;
        }

        break;
    }

    case REVERSING: {
        for (int i = 0; i < NUM_FINGERS; i++) {
            motorData->servos[i].write(motorData->servos[i].read() - 5);
        }
        cerealPush("Excessive average force! Reversing all fingers...");
        if (millis() - motorData->lastTick > reverseDuration) {
            currentState = IDLE;
            motorData->lastTick = millis();
        }
        break;
    }

    case IDLE:
    default: {
        if (millis() - motorData->lastTick > 200) {
            currentState = MOVING_TO_TARGET;
            motorData->lastTick = millis();
        }
        break;
    }
  }
  return currentState;
}
