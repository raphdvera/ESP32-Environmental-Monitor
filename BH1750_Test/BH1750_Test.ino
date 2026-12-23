#include <Wire.h>
#include <BH1750.h>

BH1750 lightMeter;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin();

  if(!lightMeter.begin()) {
    Serial.println("BH1750 not found!");
    while (1) {
      delay(1000);
    }
  }

  Serial.println("BH1750 connected successfully!");
}

void loop() {
  float lux = lightMeter.readLightLevel();

  Serial.print("Light intensity: ");
  Serial.print(lux);
  Serial.println(" lx");

  delay (2000);
}
