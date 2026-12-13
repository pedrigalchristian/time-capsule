/**
 * @file main-hello.cpp
 * @brief Set up the sound-board pins and print "Hello World" every 500 ms
 *        (PlatformIO env: hello).
 *
 * Also holds the first draft of the decimal-to-binary helpers used in
 * main-main.cpp.
 */
#include <Arduino.h>
#include <math.h>

// Pins
//const int num_pins = 8;
int pins[8] = {12, 11, 10, 9, 8, 7, 6, 5};

void decToBinary(int n, int binaryNum[], uint32_t size);
uint32_t getSize(int n);
int* createArray(int size);

void setup() {
    for (int i = 0; i < 8; i++) {
        Arduino_h::pinMode(pins[i], OUTPUT);
    }   

    delay(2000);
    
    Serial.begin(9600);

}

void loop() {
    Serial.println("Hello World");

    delay(500);
}

/** @brief Allocate an int array on the heap. */
// create Array
int* createArray(int size) {

    int* newArray = (int*)malloc(sizeof(uint32_t)*size);

    return newArray;
}

/** @brief Number of bits needed to write `n` in binary. */
// get Size
uint32_t getSize(int n) {
    return floor(log(n)/log(2)) + 1;
}

// from 0 to n in decimal
/** @brief Decimal-to-binary conversion (body is commented out). */
// function to convert decimal to binary 
void decToBinary(int n, int binaryNum[], uint32_t size) 
{   
    
    // for (uint32_t i = size - 1; i > 0; i--) {
    //     binaryNum[i] = n % 2;
    //     Serial.println(binaryNum[i]);
    //     n = n / 2;
    // }
    
    //// counter for binary array 
    //int i = 0; 
    //while (n > 0) { 
  //
    //    // storing remainder in binary array 
    //    binaryNum[i] = n % 2; 
    //    n = n / 2; 
    //    i++; 
    //} 
    
    // Flip the array
    // uint32_t temp;
    // for (uint32_t h = 0; h < size/2; h++) {
    //     temp = binaryNum[h];
    //     binaryNum[h] = binaryNum[size - 1 - h];
    //     binaryNum[size - 1 - h] = temp;
    // }

    // Print the result
    // for (uint32_t h = 0; h < size; h++) {
    //     Serial.println(binaryNum[h]);
    // }


} 