/**
 * @file led.cpp
 * @brief COLOR_MAP contents and Led implementation.
 */
#include "led.h"

/** @brief Build the table behind COLOR_MAP. */
std::map<Color, Rgb> createColorMap() {
    std::map<Color, Rgb> colors;

    colors.insert(std::make_pair(Color::Red,    Rgb(255, 0, 0)));
    colors.insert(std::make_pair(Color::Blue,   Rgb(0, 0, 255)));
    colors.insert(std::make_pair(Color::Orange, Rgb(255, 165, 0)));
    colors.insert(std::make_pair(Color::Green,  Rgb(0, 128, 0)));
    colors.insert(std::make_pair(Color::Yellow, Rgb(255, 255, 0)));
    colors.insert(std::make_pair(Color::Purple, Rgb(128, 0, 128)));
    colors.insert(std::make_pair(Color::White,  Rgb(255, 255, 255)));

    return colors;
}

const std::map<Color, Rgb> Led::ColorMap = createColorMap();

Led::Led()
    : red(0), green(0), blue(0)
{}

Led::Led(uint8_t red, uint8_t green, uint8_t blue)
    : red(red), green(green), blue(blue)
{}

Led::Led(Rgb rgb)
    : red(rgb.Red), green(rgb.Green), blue(rgb.Blue)
{}

Led::Led(Color color) 
    : Led(ColorMap.find(color)->second)
{}

void Led::setColor(Rgb rgb)
{
    this->red = rgb.Red;
    this->green = rgb.Green;
    this->blue = rgb.Blue;
}

void Led::setColor(Color color)
{
    setColor(ColorMap.find(color)->second);
}
