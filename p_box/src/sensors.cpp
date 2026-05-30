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

// record and return sensor measurements
temp_hum get_temp_hum() {

  temp_hum measurement;
  measurement.temp = sht31.readTemperature();
  measurement.hum = sht31.readHumidity();

    if (Serial) Serial.printf(
      "SENSOR READ: Temp *C = %.2f \t Hum. %% = %.2f\n\n", 
      measurement.temp, measurement.hum); 

  return measurement;                               
}

// report if any part of the measurement fails, otherwise return true
bool measurement_snitch(temp_hum measurement) {

  if (isnan(measurement.temp)){
    if (Serial) Serial.printf("Temp read failure");
    return false;
  }
  if (isnan(measurement.hum)){
    if (Serial) Serial.printf("Humidity read failure");
    return false;
  }

  return true;
}