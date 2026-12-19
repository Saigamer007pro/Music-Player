// Pins and settings. Wiring diagram: docs/images/wiring.svg
#pragma once
#define DEVICE_NAME "Music Player"   // name your phone sees

// Screen: 2.8" ILI9341 320x240, SPI
#define PIN_TFT_SCLK 18
#define PIN_TFT_MOSI 23
#define PIN_TFT_CS    5
#define PIN_TFT_DC   27
#define PIN_TFT_RST  33
#define PIN_TFT_BL   32
#define TFT_SPI_FREQ 40000000
#define TFT_ROTATION 1               // use 3 if the picture is upside down

// Amplifier: MAX98357A, I2S
#define PIN_I2S_BCLK 26
#define PIN_I2S_LRC  25
#define PIN_I2S_DIN  22

// Knob: turn = volume, press = play / pause
#define PIN_ENC_A   16
#define PIN_ENC_B   17
#define PIN_ENC_BTN 21
#define ENC_STEPS_PER_CLICK 4        // use 2 if one click jumps two steps
#define VOLUME_STEP 4                // out of 127

// Buttons (to GND)
#define PIN_BTN_PREV 19
#define PIN_BTN_NEXT 4

#define DIM_AFTER_MS (5UL * 60UL * 1000UL)   // dim when nothing plays for 5 min
