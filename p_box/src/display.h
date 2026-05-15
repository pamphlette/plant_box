#pragma once
#include <Adafruit_GFX.h>       // Graphics lib
#include <Adafruit_SSD1306.h>   // OLED screen lib

// OLED display hardware constants
#define SCREEN_WIDTH 128      // width (px)
#define SCREEN_HEIGHT 32      // height (px)
#define OLED_RESET     -1     // Reset pin #
#define SCREEN_ADDRESS 0x3C   // 0x3C for 128x32

// The display object — defined in display.cpp
extern Adafruit_SSD1306 display;

// Functions
void check_oled();
void show_temp_hum(float temp, float hum);