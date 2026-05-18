#include <stdlib.h>
#include <Arduino.h>
#include "pins.hpp"
#include "pwm.hpp"
#include "calculate.hpp"
#include "stringtheory.hpp"
#include "structure.hpp"


void setup() {
    Serial.begin(115200);

    pinMode(21, INPUT);
}

void loop() {
    StateData motorData = {0}; // Initialize all fields to 0
    State currentState = IDLE; // Start in IDLE state
    for (int i = 0; i < NUM_MOTORS; i++) {
        motorData.servos[i].attach(servoPins[i]);
        motorData.servos[i].write(0); // Start at 0 degrees or fully extended`
    }

    unsigned long buttonPressStart = 0;
    bool buttonActive = false;
    for (;;) {
        int buttonState = digitalRead(21);
        unsigned long now = millis();

        if (buttonState == HIGH) {
            if (!buttonActive) {
                buttonPressStart = now;
                buttonActive = true;
            }
            // Only register if button has been held for 250ms
            if (now - buttonPressStart >= 250) {
                for (int i = 0; i < NUM_MOTORS; i++) {
                    motorData.motors[i] = 180;
                    currentState = MOVING_TO_TARGET;
                }
            }
        } else {
            buttonActive = false;
            for (int i = 0; i < NUM_MOTORS; i++) {
                motorData.motors[i] = 0;
                currentState = MOVING_TO_TARGET;
            }
        }
        cerealPushData("Current_State", currentState);
        cerealPush("");
        currentState = stateMachine(currentState, &motorData);
    }

}

