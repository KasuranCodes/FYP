#include "stringtheory.hpp"
#include <string.h>
#include <stdio.h>
#include <Arduino.h>


void cerealPushData(const char* name, int value) {
  const int PAD_WIDTH = 25;
  int len = strlen(name);
  Serial.print(name);
  // Pad with spaces to reach PAD_WIDTH
  for (int i = len; i < PAD_WIDTH; ++i) {
    Serial.print(' ');
  }
  Serial.print("| ");
  char val[25];
  sprintf(val, "%d", value);
  len = strlen(val);
  Serial.print(val);
  for (int i = len; i < PAD_WIDTH; ++i) {
    Serial.print(' ');
  }
}

void cerealPush(const char* message) {
  Serial.println(message);
}