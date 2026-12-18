/**
 * @file main-simple-state-machine.cpp
 * @brief Step through every state, with an LED color for each one
 *        (PlatformIO env: simple-state-machine).
 *
 * Prints the current state over Serial once per cycle.
 */
#include "arduino_nano.h"
#include "AudioTimeCapsule.h"

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(F(str)); \
    Serial.print(var); \
    Serial.print(F(dlim))

#define RED_PIN A1
#define GREEN_PIN A0
#define BLUE_PIN A2

ArduinoNano nano = ArduinoNano();
AudioTimeCapsule audio = AudioTimeCapsule(nano, RED_PIN, GREEN_PIN, BLUE_PIN);

/** @brief The printable name of a state. */
const __FlashStringHelper* stateName(stateType state)
{
    switch (state) {
        case stateType::STOP:      return F("STOP");
        case stateType::RESETTING: return F("RESETTING");
        case stateType::READY:     return F("READY");
        case stateType::STARTING:  return F("STARTING");
        case stateType::EXECUTE:   return F("EXECUTE");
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
    printt("State: ", stateName(audio.getCurrentState()), "\n");
    audio.CyclicLogic();
}