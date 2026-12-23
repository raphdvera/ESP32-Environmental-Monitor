#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <BH1750.h>

Adafruit_BME280 bme;
BH1750 lightMeter;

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

  if (!lightMeter.begin()) {
    Serial.println("BH1750 not found!");
    while(1) {
      delay(1000);
    }
  }

  Serial.println("Environmental Monitoring System Ready!");
}

void loop() {
  float temperature = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0;
  float lux = lightMeter.readLightLevel();

  Serial.println("===== Environmental Monitor =====");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  Serial.print("Light intensity: ");
  Serial.print(lux);
  Serial.println( " lx");

  Serial.println("=================================");
  Serial.println();

  delay(2000);
}