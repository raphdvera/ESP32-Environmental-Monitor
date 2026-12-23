#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>
#include <WiFi.h>
#include <WebServer.h>

Adafruit_BME280 bme;
BH1750 lightMeter;

const char* ssid = "ESP32_Monitor";
const char* password = "Monitor123";

WebServer server(80);

void handleRoot() {
  float temperature = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0;
  float lux = lightMeter.readLightLevel();

  String html = "<html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<meta http-equiv='refresh' content='2'>";
  html += "<title>Environmental Monitor</title>";
  html += "</head><body>";

  html += "<h1>ESP32 Environmental Monitor</h1>";

  html +="<p> Temperature: ";
  html += String(temperature, 2);
  html += " C</p>";

  html += "<p>Humidity: ";
  html += String(humidity, 2);
  html += " %</p>";

  html += "<p>Pressure: ";
  html += String(pressure, 2);
  html += " hPa</p>";

  html += "<p>Light Intensity: ";
  html += String(lux, 2);
  html += " lx</p>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin();

  if(!bme.begin(0x77) && !bme.begin(0x76)) {
    Serial.println("BME280 not found!");
    while (1) { 
      delay(1000);
    }
  }

  if(!lightMeter.begin()) { 
    Serial.println("BH1750 not found!");
    while (1) {
      delay(1000);
    }
  }

  WiFi.mode(WIFI_AP);

  if(!WiFi.softAP(ssid, password)) {
    Serial.println("WiFi setup failed!");
    while (1) {
      delay(1000);
    }
  }

  Serial.println("WiFi Access Point created!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();

  Serial.println("Web server started!");
}

void loop() {
  server.handleClient();
}