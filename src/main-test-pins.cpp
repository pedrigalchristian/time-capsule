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