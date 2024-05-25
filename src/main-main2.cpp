#include <Arduino.h>
#include <Encoder.h>
#include <math.h>
#include <dates.hpp>

const int8_t num_personal_files = 72;
const int8_t public_songs = 10;

#define printt(str, var, dlim) \
    Serial.print(str); \
    Serial.print(var); \
    Serial.print(dlim)
;


// Sound Board
int pins[8] = {12, 11, 10, 9, 8, 7, 6, 5};

// Read if output is playing (low = playing)
int isPlayingPin = 4;
// int gndPin = 3;

// Encoder Pin
int encAPin = 2;
int encBPin = 3;
int playButton = A6;

// LED Pins
int redPin = A0;
int greenPin = A1;
int bluePin = A2;

// Toggle Switch
int togglePin = 13;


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

void displayInfo(STATE* s, EVENT* e);


// Mode Boolean
enum MODE : uint8_t { PRIVATE = 0, PUBLIC = 1};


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



void setup() {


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
    //Arduino_h::pinMode(gndPin, OUTPUT);
    //digitalWrite(gndPin, LOW);

    delay(2000);

    Serial.begin(9600);

    //Serial.println("Hello world!");

    
    //int size = getSize(desiredNumber);
    //int size = num_pins;

    // Set Song
    decToBinary(255, arr, 8);
    setSong(arr);
    


    mode = (MODE)digitalRead(togglePin);

    setColor(led, RED);



}

void loop() {

    // Read Reactive Variables
    isPressed = analogRead(playButton);
    toggleSwitch = digitalRead(togglePin);
    encoderPos = myEnc.read()/4;
    pollTime = millis();

    // printt("Button: ", isPressed, "\t");
    // printt("Last Button: ", lastPressed, "\n");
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

        sub = (encoderPos - lastEncoderPos);
        sign = sub >= 0 ? 1 : -1;

        song_num += sign*1;

        lastEncoderPos = encoderPos;
        printt("Song num: ", song_num, "\n");

        if (mode != PUBLIC) {
        song_num = constrain(song_num, 1, num_personal_files);
        }
        else {
            song_num = constrain(song_num, 100, 100 + public_songs);
        }
        }

    if (event != lastEvent ) {
        
        printt("Mode: ", mode, "\t");
        // State Machine
        handle_event(&state, &event);
        event = IDLE;
        lastEvent = event;
    }


    // Heartbeat
    if (pollTime - lastTime > 1000) {
        // printt("Heartbeat! [", pollTime, " ms]\n");

        //if (pollTime > 20000) { pollTime = 0;}
        lastTime = pollTime;
    }


    // State Machine
    delay(10);

    // Update State Variables
    lastPressed = isPressed;

}


// create Array
int* createArray(int size) {

    int* newArray = (int*)malloc(sizeof(uint32_t)*size);

    return newArray;
}

// get Size
uint32_t getSize(int n) {
    return floor(log(n)/log(2)) + 1;
}

// function to convert decimal to binary 
void decToBinary(int n, int binaryNum[], uint32_t size) 
{   
    
    Serial.println(size);
    for (uint32_t i = 0; i <= size - 1; i++) {
        binaryNum[i] = n % 2;
        n = n / 2;
    }

} 

// setColor
void setColor(RgbLight_t light, Rgb_t color) {
    analogWrite(light->RedPin, color->Red);
    analogWrite(light->GreenPin, color->Green);
    analogWrite(light->BluePin, color->Blue);

    printt("R: ", color->Red, "\t");
    printt("G: ", color->Green, "\t");
    printt("B: ", color->Blue, "\n");
}

void setSong(int arr[])
{
    for (int i = 0; i < 8; i++) {

        printt("Pin ", pins[i],":\t");
        printt("", !arr[i],"\n");

        Arduino_h::digitalWrite(pins[i], !arr[i]);
    }
}

void handle_event(STATE* state, EVENT* event) {

    if (*state == STOP) {
        printt("State: ", "STOP: ", "\t");

        if (*event == PRESS) {
            printt("Event: ", "Button! Going to Play ", "\n");

            printt("State: ", "PLAY: ", "\t");

            if (mode == PUBLIC ) {
                setColor(led, BLUE);

                decToBinary(song_num, arr, 8);
                setSong(arr);

                printt("Song: ", song_num, "\t");
            }
            else {
                setColor(led, WHITE_COLOR);
                
                // song_num = song_num % num_personal_files;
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
            printt("Event: ", "Encoder! ", "\n");
            decToBinary(255, arr, 0);
            setSong(arr);
        }
        else if (*event == TOGGLE_CHANGE) {
            printt("Event: ", "Toggle! ", "\n");


            if (mode != PUBLIC) {
                song_num = random(10, 73);
            }
            else {
                song_num = random(101, 111);
            }

            printt("Random Song: ", song_num, "\t");
        }
    }
    else if (*state == PLAY) {
        setColor(led, RED);
        decToBinary(255, arr, 8);
        setSong(arr);

        printt("Song: ", 255, "\t");

        if (*event == PRESS) {
            printt("Event: ", "Button! Going to STOP ", "\n");

            *state = STOP;
        }
        else if (*event == ENC_CHANGE) {
            printt("Event: ", "Encoder! Going to STOP ", "\n");
            decToBinary(255, arr, 8);
            setSong(arr);
            *state = STOP;
        }
        else if (*event == TOGGLE_CHANGE) {
            printt("Event: ", "Toggle! Going to STOP, Resetting Song Position ", "\n");

            if (mode != PUBLIC) {
                song_num = random(10, 73);
            }
            else {
                song_num = random(101, 111);
            }

            printt("Random Song: ", song_num, "\t");
        

            *state = STOP;
        }
    }
};



