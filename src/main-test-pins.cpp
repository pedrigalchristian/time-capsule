/**
 * @file main-test-pins.cpp
 * @brief Print the digital state of pin A5 every 50 ms
 *        (PlatformIO env: test-pins).
 *
 * Used to check the play button wiring.
 */
#include <Arduino.h>


void setup() {
    // pinMode(A6, INPUT_PULLUP);
    pinMode(A5, INPUT);
    Serial.begin(9600);
}

void loop() {
    //Serial.println(analogRead(A6));
    Serial.println(digitalRead(A5));
    delay(50);

}