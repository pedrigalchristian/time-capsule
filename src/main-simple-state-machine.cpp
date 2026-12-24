/**
 * @file main-simple-state-machine.cpp
 * @brief Step through every state, with an LED color for each one
 *        (PlatformIO env: simple-state-machine).
 *
 * Prints the state over Serial each time it changes.
 */
#include <plf/arduino_nano.h>
#include "AudioTimeCapsule.h"

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(F(str)); \
    Serial.print(var); \
    Serial.print(F(dlim))

#define RED_PIN A1
#define GREEN_PIN A0
#define BLUE_PIN A2

plf::ArduinoNano nano = plf::ArduinoNano();
AudioTimeCapsule audio = AudioTimeCapsule(nano, RED_PIN, GREEN_PIN, BLUE_PIN);

/** @brief The printable name of a state. */
const __FlashStringHelper* stateName(plf::stateType state)
{
    switch (state) {
        case plf::stateType::STOP:      return F("STOP");
        case plf::stateType::RESETTING: return F("RESETTING");
        case plf::stateType::READY:     return F("READY");
        case plf::stateType::STARTING:  return F("STARTING");
        case plf::stateType::EXECUTE:   return F("EXECUTE");
    }
    return F("UNKNOWN");
}

void setup()
{
    Serial.begin(115200);
    audio.Initialize();
}

void loop()
{
    audio.CyclicLogic();

    // The loop no longer waits, so print only when the state changes
    static plf::stateType lastState = audio.getCurrentState();
    if (audio.getCurrentState() != lastState) {
        lastState = audio.getCurrentState();
        printt("State: ", stateName(lastState), "\n");
    }
}