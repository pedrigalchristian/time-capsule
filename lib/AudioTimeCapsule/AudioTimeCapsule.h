#pragma once
#ifndef AUDIO_TIME_CAPSULE
#define AUDIO_TIME_CAPSULE

#include "subsystem.h"
#include "led.h"

class AudioTimeCapsule : public Subsystem
{
public:

    AudioTimeCapsule(Microcontroller& board, uint8_t redPin, uint8_t greenPin, uint8_t bluePin);

    void Initialize() override;

    void Stopped() override;

    void Resetting() override;

    void Ready() override;

    void Starting() override;

    void Execute() override;

private:
    Led led;
};
#endif