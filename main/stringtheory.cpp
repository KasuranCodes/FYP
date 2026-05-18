#include "stringtheory.hpp"
#include <string.h>
#include <stdio.h>
#include <Arduino.h>

const int PAD_WIDTH = 10;

void cerealPushData(const char* name, int value) {
  int len = strlen(name);
  Serial.print(name);
  // Pad with spaces to reach PAD_WIDTH
  for (int i = len; i < PAD_WIDTH; ++i) {
      Serial.print(' ');
  }
  Serial.print(": ");
  char val[25];
  sprintf(val, "%d", value);
  len = strlen(val);
  Serial.print(val);
  for (int i = len; i < PAD_WIDTH; ++i) {
      Serial.print(' ');
  }
  Serial.print(" | ");
}

void cerealPushText(const char* name, char* value) {
  int len = strlen(name);
  Serial.print(name);
  // Pad with spaces to reach PAD_WIDTH
  for (int i = len; i < PAD_WIDTH; ++i) {
      Serial.print(' ');
  }
  Serial.print(": ");
  Serial.print(value);
  for (int i = strlen(value); i < PAD_WIDTH; ++i) {
      Serial.print(' ');
  }
  Serial.print(" | ");

}


void cerealPush(const char* message) {
  Serial.println(message);
}