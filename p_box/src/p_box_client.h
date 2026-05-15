#pragma once
#include <WiFi.h>
#include <HTTPClient.h>

bool connect_wifi();
bool post_data(float temp, float hum);