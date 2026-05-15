#include <Arduino.h>
#include <Wire.h>
#include "esp_task_wdt.h"       // Manage watchdog -- revisit first if issues debugging
#include "sensors.h"
#include "display.h"
#include "error_pixel.h"
#include "p_box_client.h"

// TODO: create functions to connect + post data to pi server
// TODO: set up sensor readings + posting schedule
// TODO: set up communication & check-ins to/from phone
// TODO: wean from computer
// TODO: include neopixel as a way to check for errors before display board is up

#define WDT_TIMEOUT 10                        // seconds before watchdog reset

// pin addresses for the Qwiic connector SDA/SCL
const int SDA_PIN = 41;
const int SCL_PIN = 40;

const int FAN_PIN = 8;                            // toggle power for fan
const int BUTTON_PIN = 9;                         // record button state

#define HUMIDITY_LIMIT_UPPER 85                   // threshold to turn on the fan
#define HUMIDITY_LIMIT_LOWER 75                   // threshold to turn off the fan

bool last_button_state = 0;                       // previous state from BUTTON_PIN
const unsigned long SENSOR_INTERVAL = 5*60*1000;  // sensing/posting frequency
unsigned long last_sensor_read = 0;           

void setup() {
  esp_task_wdt_init(WDT_TIMEOUT, true);       // true = panic/reset on timeout
  esp_task_wdt_add(NULL);                     // subscribe the current task (loop)

  pinMode(FAN_PIN, OUTPUT);                   // turn on FAN_PIN
  Wire.begin(SDA_PIN, SCL_PIN);               // start i2c connection with qwiik pins
  pinMode(BUTTON_PIN, INPUT_PULLDOWN);        // BUTTON_PIN is 0 until pressed
  last_button_state = digitalRead(BUTTON_PIN);

  #if defined(NEOPIXEL_POWER)                 // set pixel pin to high
    pinMode(NEOPIXEL_POWER, OUTPUT);          // #if allows this to be re-used for other boards
    digitalWrite(NEOPIXEL_POWER, HIGH);
  #endif

  // try to connect to Serial for 10 seconds
  Serial.begin(9600);
  uint32_t const start = millis();
  while (!Serial && millis() - start < 10000);
  if (Serial) Serial.println("Serial monitor connection established!");

  // pixels.begin();                         // INITIALIZE NeoPixel strip object
  // pixels.setBrightness(50);    
  check_oled();
  check_temp_hum_sensor();  
  // connect_wifi();  
}

void loop() {
  esp_task_wdt_reset();                           // kick the watchdog
  bool button_state = digitalRead(BUTTON_PIN);

  unsigned long now = millis();
  if (now - last_sensor_read >= SENSOR_INTERVAL) {
    
    last_sensor_read = now;
    temp_hum measurement = get_temp_hum();

    // turn on fan if humidity is greater than threshold
    if (measurement.hum >= HUMIDITY_LIMIT_UPPER) {
      digitalWrite(FAN_PIN, HIGH);                // turn fan on
    } else if (measurement.hum <= HUMIDITY_LIMIT_LOWER) {
      digitalWrite(FAN_PIN, LOW);                 // turn fan off
    }

    // TODO: Make a POST to api somewhere in sensor interval
    // post_data(measurement.temp, measurement.hum);

    // show current temp + humidity if button is pressed
    if (last_button_state == 0 && button_state == 1) {
      if (Serial) Serial.println("Button Pressed!");
      if (!isnan(measurement.temp) && !isnan(measurement.hum)) {
        show_temp_hum(measurement.temp, measurement.hum);
      } else {
        if (Serial) Serial.println("Sensor read failed, skipping display");
      }
    }
    last_button_state = button_state;
  }
}