#include "display.h"
#include <Arduino.h>

// TODO: show_tem_hum assumes valid floats but sensor function doesn't validate them

// Define (construct) the display object — this is the ONE place it lives in memory
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// initiates oled
void check_oled(){
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {    // check display functionality
    if (Serial) Serial.println(F("SSD1306 allocation failed")); 
    for(;;); // Don't proceed, loop forever
}

  // Put screen into a blank state 
  display.clearDisplay();
  display.display();

  // Set OLED text settings 
  display.setTextSize(2);                 // 10x16 pixels per character (large)
  display.setTextColor(SSD1306_WHITE);   
  display.cp437(true);                    // special chars library to include degrees symbol
}

// Turns screen on for 5 seconds to show the sensor's current temp + humidity
// Assumes both temperature & humidity are valid floats 
void show_temp_hum(float temp, float hum) {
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

    display.clearDisplay();       // clear & push blank screen to OLED
    display.display();
}