/**
 * @file main-test.cpp
 * @brief Empty sketch that checks the display, encoder, and dates.hpp headers
 *        compile together (PlatformIO env: test).
 */
#include <Arduino.h>
#include <Encoder.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <math.h>
#include <dates.hpp>

void setup(){
    Serial.begin(9600);
}

void loop(){
}