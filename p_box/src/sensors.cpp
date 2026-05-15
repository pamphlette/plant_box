#include "sensors.h"
#include <Arduino.h>

//QUESTION: Why is the sensor library requested in the .h file and not here?

//TODO: what happens if the value returned by get_temp_hum is nan?

// Create sht31 object — this lives here in memory alone
Adafruit_SHT31 sht31 = Adafruit_SHT31();

void check_temp_hum_sensor() {
  if (!sht31.begin(0x44)) {                             // Set to 0x45 for alternate i2c addr
    if (Serial) Serial.println("Couldn't find SHT31");  // DEBUG
    while (1) delay(1);
  }
}

temp_hum get_temp_hum() {

  temp_hum measurement;
  measurement.temp = sht31.readTemperature();
  measurement.hum = sht31.readHumidity();

  if (! isnan(measurement.temp)) {                        // check if 'is not a number'
    if (Serial) Serial.print("Temp *C = "); 
    if (Serial) Serial.print(measurement.temp); 
    if (Serial) Serial.print("\t\t");
  } else { 
    if (Serial) Serial.println("Failed to read temperature");
  }
  
  if (! isnan(measurement.hum)) {                         // check if 'is not a number'
    if (Serial) Serial.print("Hum. % = "); 
    if (Serial) Serial.println(measurement.hum);
  } else {
    if (Serial) Serial.println("Failed to read humidity");
  }
  return measurement;                                     // return values
}