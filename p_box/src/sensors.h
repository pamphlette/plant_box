#pragma once 
#include "Adafruit_SHT31.h"     // SHT30 temp/hum sensor lib

// Struct for single temperature + humidity reading
struct temp_hum {
  float temp;
  float hum;
};

// The SHT31 sensor object — defined in sensor.cpp
// extern = "this exists, go find it at link time"
extern Adafruit_SHT31 sht31;

// Function declarations
void check_temp_hum_sensor();
temp_hum get_temp_hum();
bool measurement_snitch(temp_hum measurement);