/**
 * @file main-encoder2.cpp
 * @brief Print the rotary encoder position using the PJRC Encoder
 *        library (PlatformIO env: encoder2).
 *
 * Based on the library's public-domain Basic example.
 */
#include <Arduino.h>
#include <Encoder.h>

/* Encoder Library - Basic Example
 * http://www.pjrc.com/teensy/td_libs_Encoder.html
 *
 * This example code is in the public domain.
 */

// Change these two numbers to the pins connected to your encoder.
//   Best Performance: both pins have interrupt capability
//   Good Performance: only the first pin has interrupt capability
//   Low Performance:  neither pin has interrupt capability


Encoder myEnc(A4, A3);
//   avoid using pins with LEDs attached

void setup() {
  Serial.begin(9600);
  Serial.println("Basic Encoder Test:");
  pinMode(A3, INPUT);
}

long oldPosition  = -999;

void loop() {
  long newPosition = myEnc.read()/4;
  if (newPosition != oldPosition) {
    oldPosition = newPosition;
    Serial.println(newPosition);
  }
}