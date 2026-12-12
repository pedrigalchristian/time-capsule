#pragma once
#ifndef LED
#define LED
#include <stdint.h>
#include <StandardCplusplus.h>
#include <map>
#include <utility.h>

// LED Object
struct Rgb {
    uint8_t Red;
    uint8_t Green;
    uint8_t Blue;

    Rgb(uint8_t red, uint8_t green, uint8_t blue)
        : Red(red), Green(green), Blue(blue) {}
} ;  

enum class Color
{
    Red,
    Orange,
    Yellow,
    Green,
    Blue,
    Purple,
    White
};

extern const std::map<Color, Rgb> COLOR_MAP;




class Led
{
    public:
        // Default Constructor
        Led();
        // Constructor with inputs
        Led(uint8_t red, uint8_t green, uint8_t blue);

        // Constructor with inputs
        Led(Rgb rgb);

        // Setters
        void setColor(Rgb rgb);

        uint8_t red;
        uint8_t green;
        uint8_t blue;  
};

#endif