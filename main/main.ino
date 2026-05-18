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
    char *states[4] = {"Idle", "Rotating", "Checking", "Reversing"};
    char reason[25];
    int forwards;
    int allowed;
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
                    if (allowed) motorData.motors[i] = 180;
                    forwards = 1;
                }
            }
        } else {
            buttonActive = false;
            for (int i = 0; i < NUM_MOTORS; i++) {
                motorData.motors[i] = 0;
                forwards = 0;
                allowed = 1;
            }
        }
        

        if (millis() - motorData.lastTick > 50) {
            for (int i = 0; i < 1; i++) {
                int pot = potToAngle(analogRead(potPins[i]));
                int mot = motorData.motors[i];
                int lastPot = motorData.lastAngles[i];
                if (!allowed & forwards) {
                    currentState = IDLE;
                    strcpy(reason, "Still stuck:(");

                }
                else {
                    if (mot - 5 < pot && pot < mot + 5 ) {
                        currentState = IDLE;
                        strcpy(reason, "At Target");
                    }
                    else if (!forwards) {
                        currentState = MOVING_TO_TARGET;
                        strcpy(reason, "Going Home");
                    }
                    else if (lastPot - 2 < pot && pot < lastPot + 2 & motorData.lastState == MOVING_TO_TARGET) {
                        currentState = REVERSING;
                        allowed = 0;
                        strcpy(reason, "Stuck :(");
                    }
                    else if (mot > pot & forwards & allowed) {
                        currentState = MOVING_TO_TARGET;
                        strcpy(reason, "Moving To The Target");
                    }
                    else {
                        currentState = IDLE;
                        strcpy(reason, "IDFK");
                    }
                }
                motorData.lastAngles[i] = pot;
            }
            motorData.lastTick = millis();

            cerealPushData("Actual", analogRead(potPins[0]));
            cerealPushData("Angle", potToAngle(analogRead(potPins[0])));
            cerealPushData("Last", motorData.lastAngles[0]);

            cerealPushData("Target", motorData.motors[0]);
            cerealPushText("State", states[currentState]);
            cerealPushText("Reason", (char*) reason);
            cerealPushText("Allowed?", (allowed) ? (char*) "True" : (char*) "False");
            cerealPush("");
        }


        // cerealPushText("Forwards?", (forwards) ? (char*) "True" : (char*) "False");



        currentState = stateMachine(currentState, &motorData);
        motorData.lastState = currentState;
    }

}

