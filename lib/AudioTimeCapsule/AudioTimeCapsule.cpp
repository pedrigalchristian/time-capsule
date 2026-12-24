#include "AudioTimeCapsule.h"

using namespace plf;

/// How long each state shows its color before moving on.
static constexpr uint32_t STATE_DURATION_MS = 1000;

AudioTimeCapsule::AudioTimeCapsule(Microcontroller& board, uint8_t redPin, uint8_t greenPin, uint8_t bluePin)
    : Subsystem(board),
      led(redPin, greenPin, bluePin)
    {}

void AudioTimeCapsule::Initialize()
{
    // Register components
    registerComponent(led);

    Subsystem::Initialize();
}

void AudioTimeCapsule::Stopped()
{
    led.setColor(Color::Red);

    if (timeInState() >= STATE_DURATION_MS)
        changeState(stateType::RESETTING);
}

void AudioTimeCapsule::Resetting()
{
    led.setColor(Color::Blue);

    if (timeInState() >= STATE_DURATION_MS)
        _TaskComplete = true;
}

void AudioTimeCapsule::Ready()
{
    led.setColor(Color::Green);

    if (timeInState() >= STATE_DURATION_MS)
        changeState(stateType::STARTING);
}

void AudioTimeCapsule::Starting()
{
    led.setColor(Color::White);

    if (timeInState() >= STATE_DURATION_MS)
        _TaskComplete = true;
}

void AudioTimeCapsule::Execute()
{
    led.setColor(Color::Off);

    if (timeInState() >= STATE_DURATION_MS)
        changeState(stateType::STOP);
}
