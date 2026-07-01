#include "display.h"
#include <Arduino.h>

// TODO: show_tem_hum assumes valid floats but sensor function doesn't validate them
// TODO: pixel flash if the OLED fails?

bool oled_available = false;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); // display object — the ONE place it lives in memory

// initiates oled
void check_oled(){
  oled_available = display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  if (!oled_available) {    // check display functionality
    if (Serial) Serial.println(F("SSD1306 allocation failed - continuing without display"));
    return;
  }
  clear_scrn();

  // Set OLED text settings 
  display.setTextSize(2);                 // 10x16 pixels per character (large)
  display.setTextColor(SSD1306_WHITE);   
  display.cp437(true);                    // special chars library to include degrees symbol

  display.println(F("OLED OK"));          // visual startup check
  display.display();
  delay(1000);   
  clear_scrn();
}

// Turns screen on for 5 seconds to show the sensor's current temp + humidity
// Assumes both temperature & humidity are valid floats 
void show_temp_hum(float temp, float hum) {
    if (!oled_available) return;

    // Draw new screen
    display.clearDisplay();
    display.setCursor(0, 0);

    display.print(F("Temp:"));
    display.print(temp);
    display.println();

    display.print(F("Hum: "));
    display.print(hum);
    display.println();

    display.display();            // show for 5 seconds
    delay(5000);                  // note watchdog timer is 10 sec! May interfere
    clear_scrn();
}

// clear screen contents and push blank screen to oled
void clear_scrn(){
  if (!oled_available) return;
  display.clearDisplay();
  display.display();
}