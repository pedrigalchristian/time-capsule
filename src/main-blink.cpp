/**
 * @file main-blink.cpp
 * @brief Blink the RGB LED red, one second on and off (PlatformIO env: blink).
 *
 * Checks the Machine -> Subsystem -> Led hierarchy on real hardware.
 */
#include "arduino_nano.h"
#include "machine.h"
#include "subsystem.h"
#include "led.h"

#define RED_PIN A1
#define GREEN_PIN A0
#define BLUE_PIN A2

// Create Arduino board
ArduinoNano nano = ArduinoNano();

// Create components, subsystems, and machine
Led led = Led(RED_PIN, GREEN_PIN, BLUE_PIN);
Subsystem lights = Subsystem();
Machine machine = Machine(nano);

// the setup function runs once when you press reset or power the board
void setup() {
  lights.registerComponent(led);
  machine.registerSubsystem(lights);
  machine.Initialize();
  led.setColor(Color::Green);
}

// the loop function runs over and over again forever
void loop() {
  delay(1000);
  led.setColor(Color::Off);
  machine.CyclicLogic();
  delay(1000);
  led.setColor(Color::Red);
  machine.CyclicLogic();
}
