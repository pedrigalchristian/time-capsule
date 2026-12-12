/**
 * @file main-main.cpp
 * @brief Time capsule music box firmware (PlatformIO env: main).
 *
 * An Arduino Nano selects and plays recordings on a sound board:
 *  - Turning the rotary encoder picks a track number (wraps at 0-255).
 *  - Pressing the button plays or stops the track.
 *  - The toggle switch chooses the private playlist (dated personal
 *    recordings, listed in dates.hpp) or the public playlist.
 *  - A 128x64 SSD1306 OLED shows the state, playlist, track, and the date it
 *    was recorded.
 *  - An RGB LED shows the state: red stopped, white private, blue public.
 *
 * The track is sent to the sound board as an 8-bit number on eight
 * active-low trigger pins.
 *
 * @author Christian Pedrigal
 */
#include <Arduino.h>
#include <Encoder.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiAvrI2c.h"

#include <math.h>
#include <dates.hpp>



const uint8_t num_personal_files = 72;
const uint8_t public_songs = 10;

/// Print a label, a value, and a delimiter on one Serial line.
#define printt(str, var, dlim) \
    Serial.print(F(str)); \
    Serial.print(var); \
    Serial.print(F(dlim))
;

// 0X3C+SA0 - 0x3C or 0x3D
#define I2C_ADDRESS 0x3C

// Define proper RST_PIN if required.
#define RST_PIN -1

SSD1306AsciiAvrI2c oled;

// Desired Song
int const desiredNumber = 254;

// Sound Board
int const pins[8] = {12, 11, 10, 9, 8, 7, 6, 5};

// Read if output is playing (low = playing)
static const int isPlayingPin = 4;
static const int gndPin = 3;

// Encoder Pin
static const int encAPin = A3;
static const int encBPin = 2;
static const int playButton = A6;

// LED Pins
static const int redPin = A0;
static const int greenPin = A1;
static const int bluePin = A2;

// Toggle Switch
static const int togglePin = 13;


// LED Object
struct Rgb {
    uint16_t Red;
    uint16_t Green;
    uint16_t Blue;
} ;  
typedef struct Rgb* Rgb_t;

Rgb_t ORANGE = (Rgb_t)malloc(sizeof(Rgb));
Rgb_t BLUE = (Rgb_t)malloc(sizeof(Rgb));
Rgb_t RED = (Rgb_t)malloc(sizeof(Rgb));
Rgb_t BLACK_COLOR = (Rgb_t)malloc(sizeof(Rgb));
Rgb_t WHITE_COLOR = (Rgb_t)malloc(sizeof(Rgb));

struct RgbLight {
    uint8_t RedPin;
    uint8_t GreenPin;
    uint8_t BluePin;
};
typedef RgbLight* RgbLight_t;

// Initialize light
RgbLight_t led = (RgbLight_t)malloc(sizeof(RgbLight));

// setColor
void setColor(RgbLight_t light, Rgb_t color);

// State Machine
enum STATE : uint8_t { STOP = 0, PLAY = 1 };
STATE state = STOP;

enum EVENT : uint8_t { PRESS = 0, ENC_CHANGE = 1, TOGGLE_CHANGE = 2, IDLE = 99 };
EVENT event = IDLE;

// Function
void handle_event(STATE* s, EVENT* e);

void setSong(int arr[]);



// Mode Boolean
enum MODE : uint8_t { PRIVATE = 0, PUBLIC = 1};

void displayInfo(STATE* s, EVENT* e, MODE* m);

// Initialize Encoder
Encoder myEnc(encAPin, encBPin);


// Song Conversion
void decToBinary(int n, int binaryNum[], uint32_t size);
uint32_t getSize(int n);
int* createArray(int size);

// Reactive Variables (Inputs)
uint8_t isPressed = digitalRead(playButton);
int32_t encoderPos = myEnc.read()/4;
uint8_t toggleSwitch = digitalRead(togglePin);
int pollTime = millis();

// Inputs for public
MODE mode;
int32_t song_num = 255;

// State Variables
uint8_t lastPressed = 1;
uint8_t lastToggle = toggleSwitch;
int32_t lastEncoderPos = -999;
EVENT lastEvent = event;
int lastTime = pollTime;

// Temp calculation variable
int8_t sub;
int8_t sign;

// Create array
int* arr = createArray(8);

/**
 * @brief Configure all pins, define the LED colors, select silence on the
 *        sound board, and read the starting playlist mode.
 */
void setup() {

    Serial.begin(115200);

    Serial.println(F("Starting!"));

    #if RST_PIN >= 0
    oled.begin(&Adafruit128x64, I2C_ADDRESS, RST_PIN);
    #else // RST_PIN >= 0
    oled.begin(&Adafruit128x64, I2C_ADDRESS);
    #endif // RST_PIN >= 0
    // Call oled.setI2cClock(frequency) to change from the default frequency.
    oled.setFont(Adafruit5x7);


    // Init LED Display
    oled.clear();

    //Colors in RGB
    ORANGE->Red = 255; ORANGE->Green = 127; ORANGE->Blue = 5;
    WHITE_COLOR->Red = 255; WHITE_COLOR->Green = 255; WHITE_COLOR->Blue = 255;
    BLUE->Red = 0; BLUE->Green = 0; BLUE->Blue = 255;
    RED->Red = 255; RED->Green = 0; RED->Blue = 0;
    BLACK_COLOR->Red = 0; BLACK_COLOR->Green = 0; BLACK_COLOR->Blue = 0;

    // Set Pins
    for (int i = 0; i < 8; i++) {
        Arduino_h::pinMode(pins[i], OUTPUT);
        Arduino_h::digitalWrite(pins[i], HIGH);
    }   
    

    delay(1000);

    Arduino_h::pinMode(isPlayingPin, INPUT);

    led->RedPin = redPin;
    led->GreenPin = greenPin;
    led->BluePin = bluePin;

    Arduino_h::pinMode(led->RedPin, OUTPUT);
    Arduino_h::pinMode(led->GreenPin, OUTPUT);
    Arduino_h::pinMode(led->BluePin, OUTPUT);

    Arduino_h::pinMode(playButton, INPUT);

    Arduino_h::pinMode(togglePin, INPUT);

    // Ground pin
    Arduino_h::pinMode(gndPin, OUTPUT);
    digitalWrite(gndPin, LOW);

    delay(2000);


    //Serial.println("Hello world!");

    
    //int size = getSize(desiredNumber);
    //int size = num_pins;

    // Set Song
    decToBinary(desiredNumber, arr, 8);
    setSong(arr);
    


    mode = (MODE)digitalRead(togglePin);

    setColor(led, RED);



}

/**
 * @brief Poll the button, toggle, and encoder; turn changes into events and
 *        pass them to handle_event().
 */
void loop() {

    // Read Reactive Variables
    isPressed = analogRead(playButton);
    toggleSwitch = digitalRead(togglePin);
    encoderPos = myEnc.read()/4;
    pollTime = millis();

    //printt("Button: ", isPressed, "\t");
    //printt("Last Button: ", lastPressed, "\n");
// 
    // printt("Event: ", event, "\t");
    // printt("Last Event: ", lastEvent, "\n");

    // printt("Encoder position: ", encoderPos, "\t");
    // printt("Last Encoder position: ", lastEncoderPos, "\n");

    // Update Inputs
    mode = (MODE)toggleSwitch;

    // Update State Variables
    if (isPressed == 0 && lastPressed > 200) {
        event = PRESS;
        lastPressed = isPressed;

    }
    if (toggleSwitch != lastToggle) {
        event = TOGGLE_CHANGE;
        lastToggle = toggleSwitch;

        
    }
    if (encoderPos != lastEncoderPos) {
        event = ENC_CHANGE;

        // Song num is a number in circular array between 0 - 55

        // Handle jumps in encoder position
        sub = (encoderPos - lastEncoderPos);
        sign = sub >= 0 ? 1 : -1;
        song_num += sign*1;

        song_num = song_num % 256; // Circular array for incrementing
        if (song_num < 0) song_num = 255; // Circular array for decrementing

        lastEncoderPos = encoderPos;
        printt("Song num: ", song_num, "\n");
    }
    if (event != lastEvent ) {
        
        printt("Mode: ", mode, "\t");
        // State Machine
        handle_event(&state, &event);

        displayInfo(&state, &event, &mode);
        oled.println(song_num);
        oled.println(datesArray[song_num - 1]);

        event = IDLE;
        lastEvent = event;
    }


    // Heartbeat
    if (pollTime - lastTime > 1000) {
        // printt("Heartbeat! [", pollTime, " ms]\n");

        if (pollTime > 20000) { pollTime = 0;}
        lastTime = pollTime;
    }


    // State Machine
    delay(10);

    // Update State Variables
    lastPressed = isPressed;

}

/**
 * @brief Show the state, playlist, and last event on the OLED.
 */
// Display Text
void displayInfo(STATE* s, EVENT* e, MODE* m) {
    oled.clear();

    // Print State
    switch (*s) {
        case PLAY:
            oled.println(F("PLAYING ")); 
            break;
        case STOP:
            oled.println(F("PAUSED "));
            break;
    }
    
    switch (*m) {
        case PRIVATE:
            oled.println(F("PRIVATE PLAYLIST!\n"));
            break;
        case PUBLIC:
            oled.println(F("PUBLIC PLAYLIST!\n"));
            break;
    }
    // Print State
    oled.print(F("Event: "));
    switch (*e) {
        case TOGGLE_CHANGE:
            oled.println(F("TOGGLED MODE")); 
            break;
        case ENC_CHANGE:
            oled.println(F("ENC CHANGE"));
            break;
        case PRESS:
            oled.println(F("BUTTON PRESS"));
            break;
        case IDLE:
            break;
    }


}

/**
 * @brief Allocate an int array on the heap.
 * @param size Number of elements
 * @return Pointer to the new (uninitialized) array
 */
// create Array
int* createArray(int size) {

    int* newArray = (int*)malloc(sizeof(uint32_t)*size);

    return newArray;
}

/**
 * @brief Number of bits needed to write `n` in binary.
 */
// get Size
uint32_t getSize(int n) {
    return floor(log(n)/log(2)) + 1;
}

/**
 * @brief Write the low `size` bits of `n` into `binaryNum`, least
 *        significant bit first.
 * @param n Number to convert
 * @param binaryNum Output array of 0/1 values (at least `size` long)
 * @param size Number of bits to write
 */
// function to convert decimal to binary 
void decToBinary(int n, int binaryNum[], uint32_t size) 
{   
    
    Serial.println(size);
    for (uint32_t i = 0; i <= size - 1; i++) {
        binaryNum[i] = n % 2;
        n = n / 2;
    }

} 

/**
 * @brief Drive the RGB LED to a color and print the values.
 * @param light LED pin set
 * @param color Red, green, and blue values (0-255)
 */
// setColor
void setColor(RgbLight_t light, Rgb_t color) {
    analogWrite(light->RedPin, color->Red);
    analogWrite(light->GreenPin, color->Green);
    analogWrite(light->BluePin, color->Blue);

    printt("R: ", color->Red, "\t");
    printt("G: ", color->Green, "\t");
    printt("B: ", color->Blue, "\n");
}

/**
 * @brief Select a track on the sound board.
 *
 * Writes each bit to one of the eight trigger pins (inverted, because the
 * inputs are active low).
 *
 * @param arr Track number in binary, least significant bit first
 */
void setSong(int arr[])
{
    for (int i = 0; i < 8; i++) {

        printt("Pin ", pins[i],":\t");
        printt("", !arr[i],"\n");

        Arduino_h::digitalWrite(pins[i], !arr[i]);
        delay(50);
    }
}

/**
 * @brief Advance the play/stop state machine for one input event.
 *
 * From STOP, a button press starts playback: public mode sets the LED blue;
 * private mode sets it white and selects the chosen recording. From PLAY,
 * any event stops playback (track 255 = silence) and sets the LED red; a
 * mode toggle also resets the track number.
 *
 * @param state Current state, updated in place
 * @param event Event to handle
 */
void handle_event(STATE* state, EVENT* event) {

    if (*state == STOP) {
        printt("State: ", "STOP: ", "\t");

        if (*event == PRESS) {
            printt("Event: ", F("Button! Going to Play "), "\n");

            printt("State: ", F("PLAY: "), "\t");

            if (mode == PUBLIC ) {
                setColor(led, BLUE);

            //printt("Public mode! ", "\t" ,"\t");

            }
            else {
                setColor(led, WHITE_COLOR);
                
                song_num = song_num % num_personal_files;
                decToBinary(song_num, arr, 8);
                setSong(arr);

                printt("Song: ", song_num, "\t");
                if (song_num >= 0) {
                    printt("Date: ", datesArray[song_num - 1], "\t");
                }
            //printt("Private mode! ", "\t" ,"\t");
            }

            *state = PLAY;
        }
        else if (*event == ENC_CHANGE) {
            printt("Event: ", F("Encoder! "), "\n");
        }
        else if (*event == TOGGLE_CHANGE) {
            printt("Event: ", F("Toggle! "), "\n");
        }
    }
    else if (*state == PLAY) {
        setColor(led, RED);
        decToBinary(255, arr, 8);
        setSong(arr);

        printt("Song: ", 255, "\t");

        if (*event == PRESS) {
            printt("Event: ", F("Button! Going to STOP "), "\n");

            *state = STOP;
        }
        else if (*event == ENC_CHANGE) {
            printt("Event: ", F("Encoder! Going to STOP "), "\n");
            *state = STOP;
        }
        else if (*event == TOGGLE_CHANGE) {
            printt("Event: ", F("Toggle! Going to STOP, Resetting Song Position "), "\n");

            // Resetting song position
            song_num = 0;

            *state = STOP;
        }
    }
};



