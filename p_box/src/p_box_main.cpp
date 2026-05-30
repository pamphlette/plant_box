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
// TODO: include neopixel as a way to check for errors before display board is up?

#define WDT_TIMEOUT 10                            // seconds before watchdog reset

// pin addresses for the Qwiic connector SDA/SCL
const int SDA_PIN = 41;
const int SCL_PIN = 40;

const int FAN_PIN = 8;                            // toggle power for fan
const int BUTTON_PIN = 9;                         // record button state

#define HUMIDITY_LIMIT_UPPER 80                   // threshold to turn on the fan
#define HUMIDITY_LIMIT_LOWER 70                   // threshold to turn off the fan

bool last_button_state = 0;                       // previous state from BUTTON_PIN
const unsigned long REPORT_INTERVAL = 5*60*1000;  // post to server frequency
const unsigned long SENSOR_INTERVAL = 60*1000;    // sensor read frequency
unsigned long last_server_post = 0;
unsigned long last_sensor_read = 0;

temp_hum reading;
bool read_ok;         

void setup() {
  esp_task_wdt_init(WDT_TIMEOUT, true);           // config watchdog timer

  pinMode(FAN_PIN, OUTPUT);                       // turn on FAN_PIN
  Wire.begin(SDA_PIN, SCL_PIN);                   // start i2c connection with qwiik pins
  pinMode(BUTTON_PIN, INPUT_PULLDOWN);            // BUTTON_PIN is 0 until pressed
  last_button_state = digitalRead(BUTTON_PIN);

  #if defined(NEOPIXEL_POWER)                     // set pixel pin to high
    pinMode(NEOPIXEL_POWER, OUTPUT);              // #if allows this to be re-used for other boards
    digitalWrite(NEOPIXEL_POWER, HIGH);
  #endif

  // try to connect to Serial for 10 seconds
  Serial.begin(9600);
  uint32_t const start = millis();
  while (!Serial && millis() - start < 10000);
  if (Serial) Serial.println("Serial monitor connection established!");

  // pixels.begin();                            // INITIALIZE NeoPixel strip object
  // pixels.setBrightness(50);    
  check_oled();
  check_temp_hum_sensor();  
  connect_wifi();  

  esp_task_wdt_add(NULL);                         // subscribe the current task (loop)
}

// 1. Check if it's "time" to post data to the server and post if it is
// 2. Check if fan needs to be turned on or off
// 3. Display data on the screen if user requests it
void loop() {
  esp_task_wdt_reset();                           // kick the watchdog
  bool button_state = digitalRead(BUTTON_PIN);
  unsigned long now = millis();

  // Get new sensor reading at designated interval
  if (now - last_sensor_read >= SENSOR_INTERVAL) {
    last_sensor_read = now;
    reading = get_temp_hum();
    read_ok = measurement_snitch(reading);
  }

  // 1. Post data only if both values OK and it is time 
  if (read_ok && (now - last_server_post >= REPORT_INTERVAL)) {
    last_server_post = now;
    post_data(reading.temp, reading.hum);
  }
 
  // 2. adjust fan (on/off) as needed, or turn off if a sensor is misbehaving
  if (read_ok && (reading.hum >= HUMIDITY_LIMIT_UPPER)) {
    digitalWrite(FAN_PIN, HIGH);                  // fan on
  } else if ((reading.hum <= HUMIDITY_LIMIT_LOWER) || (!read_ok)) {
    digitalWrite(FAN_PIN, LOW);                   // fan off
  }

  // 3. show state of temp + humidity if button is pressed
  if (last_button_state == 0 && button_state == 1) {
    if (Serial) Serial.println("Button Pressed!");
    show_temp_hum(reading.temp, reading.hum);
  }
  last_button_state = button_state;
}