#include "AudioTimeCapsule.h"
#include <Arduino.h> // Fix get rid of delay

using namespace plf;


AudioTimeCapsule::AudioTimeCapsule(Microcontroller& board, uint8_t redPin, uint8_t greenPin, uint8_t bluePin)
    : Subsystem(board),
      led(redPin, greenPin, bluePin)
    {};

void AudioTimeCapsule::Initialize()
{
    // Register components
    registerComponent(led);

    Subsystem::Initialize();
}

void AudioTimeCapsule::Stopped() 
{

    led.setColor(Color::Red);
    delay(1000);

    changeState(stateType::RESETTING);
}

void AudioTimeCapsule::Resetting() 
{

    led.setColor(Color::Blue);
    delay(1000);

    _TaskComplete = true;
}

void AudioTimeCapsule::Ready() 
{

    led.setColor(Color::Green);
    delay(1000);

    changeState(stateType::STARTING);
}

void AudioTimeCapsule::Starting() 
{

    led.setColor(Color::White);
    delay(1000);

    _TaskComplete = true;
}

void AudioTimeCapsule::Execute() 
{

    led.setColor(Color::Off);
    delay(1000);

    changeState(stateType::STOP);
}




