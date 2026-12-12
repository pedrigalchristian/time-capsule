/**
 * @file led.h
 * @brief RGB color types, a named color table, and an Led value class.
 *
 * @author Christian Pedrigal
 */
#pragma once
#ifndef LED
#define LED
#include <stdint.h>
#include <StandardCplusplus.h>
#include <map>
#include <utility.h>

// LED Object
/** @brief An 8-bit red, green, blue triple. */
struct Rgb {
    uint8_t Red;
    uint8_t Green;
    uint8_t Blue;

    Rgb(uint8_t red, uint8_t green, uint8_t blue)
        : Red(red), Green(green), Blue(blue) {}
} ;  

/** @brief Named colors available in COLOR_MAP. */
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

/// RGB value for each named Color (defined in led.cpp).
extern const std::map<Color, Rgb> COLOR_MAP;




/**
 * @brief The color an RGB LED should show.
 *
 * Holds the target values only; writing them to pins is left to the caller.
 */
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
        /** @brief Copy a color into red/green/blue. */
        void setColor(Rgb rgb);

        uint8_t red;
        uint8_t green;
        uint8_t blue;  
};

#endif