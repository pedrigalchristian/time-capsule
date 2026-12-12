/**
 * @file main-rgb.cpp
 * @brief Cycle the RGB LED through red, green, blue, white, and purple
 *        (PlatformIO env: rgb).
 */
#include <Arduino.h>

int redPin= A0;
int greenPin = A1;
int bluePin = A2;

void setColor(int redValue, int greenValue, int blueValue);

void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  setColor(255, 0, 0); // Red Color
  delay(1000);
  setColor(0, 255, 0); // Green Color
  delay(1000);
  setColor(0, 0, 255); // Blue Color
  delay(1000);
  setColor(255, 255, 255); // White Color
  delay(1000);
  setColor(170, 0, 255); // Purple Color
  delay(1000);
}

/**
 * @brief Write PWM values (0-255) to the red, green, and blue pins.
 */
void setColor(int redValue, int greenValue, int blueValue) {
  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}