#include <Arduino.h>
#include "secrets.h"
#include "p_box_client.h"

// TODO: Make connect_wifi return a bool

// connect to wifi before attempting to post data
bool connect_wifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > 15000) {
        if (Serial) Serial.println("WiFi connection failed");
        return false;
    }
    delay(500);
  }
  if(Serial) Serial.println("WiFi connected!");
  return true;
}

// post sensor reading to target api url
bool post_data(float temp, float hum) {
  if (WiFi.status() != WL_CONNECTED) return false;
  if (isnan(temp) || isnan(hum)) {
    if (Serial) Serial.println("ERROR: Invalid data for post_data");
    return false;
  }

  HTTPClient http;
  http.begin(API_URL);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"temp\":" + String(temp) + ",\"hum\":" + String(hum) + "}";
  int code = http.POST(payload);
  if (Serial) Serial.printf("POST %d\n", code);
  http.end();
  return (code == 200);
}