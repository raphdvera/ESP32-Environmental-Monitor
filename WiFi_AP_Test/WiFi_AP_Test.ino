#include <WiFi.h>

const char* ssid = "ESP32_Monitor";
const char* password = "Monitor123";

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_AP);

  if (WiFi.softAP(ssid, password)) {
    Serial.println("WiFi Access Point created!");
    Serial.print("Network name: ");
    Serial.println(ssid);

    Serial.print("IP Address: ");
    Serial.println(WiFi.softAPIP());
  }
  else {
    Serial.println("Failed to create WiFi network!");
  }
}

void loop() {
  
}