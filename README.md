# Time Capsule

A handheld music box that plays back a collection of dated personal audio
recordings. Turn the knob to pick a recording, press it to play, and the
screen shows the date it was recorded. A switch flips to a second, public
playlist.

The repository contains the Arduino firmware (PlatformIO) and the KiCad
design for the custom circuit board.

## How it works

| Input / output | Part | Behavior |
|---|---|---|
| Rotary encoder | KY-040 | Turn to choose the track number (wraps from 255 to 0). |
| Push button | Encoder button | Play or stop the selected track. |
| Toggle switch | SPST | Choose the private playlist (dated recordings) or the public playlist. |
| OLED screen | 128x64 SSD1306 (I2C, 0x3C) | Shows playing/paused, the playlist, the track number, and its recording date. |
| RGB LED | Common-cathode RGB | Red = stopped, white = playing private, blue = playing public. |
| Sound module | DY-SV5W | Holds the audio files; the Arduino selects a track on its 8 trigger inputs (binary, active low). |
| Power | 1S LiPo, USB-C charger, 3.7 V to 5 V booster | Battery operation. |

The controller is an Arduino Nano (ATmega328). The firmware is a two-state
(STOP/PLAY) state machine driven by button, encoder, and toggle events; see
`src/main-main.cpp`.

## Repository layout

```
.
├── platformio.ini          # One environment per src/main-*.cpp
├── include/dates.hpp       # Recording date of each private track
├── lib/                    # In-progress component framework (see below)
│   ├── cyclicfb/           # CyclicFB: Initialize() + CyclicLogic() interface
│   ├── state_machine/      # PackML-style STOP/RESETTING/READY/STARTING/EXECUTE
│   ├── subsystem/          # State machine that scans its components
│   ├── component/          # Device owned by a subsystem
│   ├── led/                # RGB color table and Led value class
│   └── state_node/         # Named state (shared with 3d-pacman)
├── src/
│   ├── main-main.cpp       # Final firmware (OLED, encoder, LED, sound board)
│   ├── main-main2.cpp      # Earlier firmware without the OLED
│   ├── main-main3.cpp      # Rewrite on the lib/ framework (in progress)
│   └── main-*.cpp          # Hardware tests (blink, rgb, encoder, OLED, pins)
├── kicad_time_capsule/     # KiCad schematic, PCB, and custom footprints
├── rename-files.sh         # Number the recordings 00001.m4a, ... by date
└── get-creation-dates.sh   # Print each recording's date for dates.hpp
```

## Building and uploading

Install [PlatformIO](https://platformio.org/), then build the environment
you need. Each environment compiles only its own `src/main-<env>.cpp`.

```bash
pio run -e main -t upload
pio device monitor -b 115200
```

| Environment | Program |
|---|---|
| `main` | Final firmware |
| `main2` | Firmware without the OLED |
| `main3` | Rewrite on the `lib/` framework (in progress; does not link yet) |
| `blink`, `hello`, `rgb`, `test-pins`, `test` | Board, LED, and pin tests |
| `encoder`, `encoder2` | Rotary encoder tests (hand-written and library) |
| `oled-display`, `oled-display2` | OLED tests (Adafruit and SSD1306Ascii libraries) |

## Preparing the audio

1. Put the recordings in a folder named `NotOrderedByDate/` next to the
   scripts.
2. Run `./get-creation-dates.sh` and paste the dates into
   `include/dates.hpp`, oldest first.
3. Run `./rename-files.sh` to rename the files `00001.m4a`, `00002.m4a`, ...
   in date order. This renames the files in place, so work on a copy.
4. Copy the numbered files to the sound module.

The scripts use macOS `stat` flags.

## Hardware design

Open `kicad_time_capsule/kicad_time_capsule.kicad_pro` in KiCad. Custom
footprints (sound module, booster, charger, battery, speaker, OLED) are in
`kicad_time_capsule/time_capsule.pretty/`.

## Author

Christian Pedrigal
