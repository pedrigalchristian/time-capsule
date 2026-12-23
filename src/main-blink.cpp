/**
 * @file main-blink.cpp
 * @brief Blink the RGB LED red, one second on and off (PlatformIO env: blink).
 *
 * Checks the Machine -> Subsystem -> Led hierarchy on real hardware.
 */
#include <plf/arduino_nano.h>
#include <plf/machine.h>
#include <plf/led.h>

#define RED_PIN A1
#define GREEN_PIN A0
#define BLUE_PIN A2

// Create Arduino board
plf::ArduinoNano nano = plf::ArduinoNano();

// Create components, subsystems, and machine
plf::Led led = plf::Led(RED_PIN, GREEN_PIN, BLUE_PIN);
plf::Subsystem lights = plf::Subsystem();
plf::Machine machine = plf::Machine(nano);

// the setup function runs once when you press reset or power the board
void setup() {
  lights.registerComponent(led);
  machine.registerSubsystem(lights);
  machine.Initialize();
  led.setColor(plf::Color::Green);
}

// the loop function runs over and over again forever
void loop() {
  delay(1000);
  led.setColor(plf::Color::Off);
  machine.CyclicLogic();
  delay(1000);
  led.setColor(plf::Color::Red);
  machine.CyclicLogic();
}
