#pragma once
#ifndef AUDIO_TIME_CAPSULE
#define AUDIO_TIME_CAPSULE

#include <plf/subsystem.h>
#include <plf/led.h>

class AudioTimeCapsule : public plf::Subsystem
{
public:

    AudioTimeCapsule(plf::Microcontroller& board, uint8_t redPin, uint8_t greenPin, uint8_t bluePin);

    void Initialize() override;

    void Stopped() override;

    void Resetting() override;

    void Ready() override;

    void Starting() override;

    void Execute() override;

private:
    plf::Led led;
};
#endif