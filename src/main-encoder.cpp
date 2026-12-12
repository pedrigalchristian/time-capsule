/**
 * @file main-encoder.cpp
 * @brief Read a rotary encoder and its push button without a library
 *        (PlatformIO env: encoder).
 *
 * Counts steps by watching channel A for changes and comparing it with
 * channel B to get the direction. Prints the pin states and count.
 */
#include <Arduino.h>
// Absolute Encoder and Button Press from Encoder
//
// Author: Christian Pedrigal
// Date: 05/10/2024
// Version: 0.0.1

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)
;

// Create Encoder structure
struct Encoder{
    uint8_t buttonPin;
    uint8_t inputAPin;
    uint8_t inputBPin;

    uint16_t AState;
    uint16_t BState;

    int32_t counter;

};
typedef struct Encoder * Encoder_t;

// Initialize Encoder
Encoder_t enc = (Encoder_t)malloc(sizeof(Encoder));


// State Machine Memory
uint16_t lastAState = 0;


/** @brief Assign and configure the encoder pins and take the first reading. */
void setup() {
    enc->buttonPin = A2;
    enc->inputAPin = A0;
    enc->inputBPin = A1;
    enc->counter = 0;

    // Digital Input
    Arduino_h::pinMode(enc->buttonPin, INPUT);
    Arduino_h::pinMode(enc->inputAPin, INPUT);
    Arduino_h::pinMode(enc->inputBPin, INPUT);


    Serial.begin(9600);

    // Initial Reading of A State
    enc->AState = Arduino_h::digitalRead(enc->inputAPin);
    lastAState = enc->AState;

}

/** @brief Update the count when channel A changes, then print the state. */
void loop() {
    // Read Pins
    uint16_t isPressed = !Arduino_h::digitalRead(enc->buttonPin);
    enc->AState = Arduino_h::digitalRead(enc->inputAPin);
    enc->BState = Arduino_h::digitalRead(enc->inputBPin);
   


    // Button Pressed (Active Low)
    printt("Button pressed: ", isPressed, "\t");
    printt("Last A State: ", lastAState, "\t");
    printt("A State: ", enc->AState, "\t");
    printt("B State: ", enc->BState, "\t");


    // Direction
    if ( enc->AState != lastAState ) {
        if (enc->BState != enc->AState) {
            (enc->counter)++;
            //// Delay
            // delay(100);
        } 
        else {
            (enc->counter)--;
        }
        

        // enc->AState = LOW;
        // enc->BState = LOW;
        
        // Delay
        delay(100);
    }

    printt("Counter: ", enc->counter, "\n");
        
    // Update Last Memory
    lastAState = enc->AState;
   




}
