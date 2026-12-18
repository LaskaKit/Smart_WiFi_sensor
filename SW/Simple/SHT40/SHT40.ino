/*
* Example code for LaskaKit Smart WiFi Sensor ESP32-C3 - SHT40 version
* Values are sent to Serial Monitor
*
* Note: This code does NOT work on the STCC4 + SHT40 version of the board.
*       There the SHT40 is connected to the STCC4, not directly to the ESP32-C3.
*
* Board:   LaskaKit Smart WiFi Sensor ESP32-C3
*
* Arduino IDE settings:
*   Board:              ESP32C3 Dev Module
*   USB CDC On Boot:    Enabled
*
* Library:
*           https://github.com/adafruit/Adafruit_SHT4X
*
*
* Made by laskakit.cz (c) 2026
*/


#include <Wire.h>
#include "Adafruit_SHT4x.h"

#define SDA     8
#define SCL     10

Adafruit_SHT4x sht4 = Adafruit_SHT4x();

void setup() {
  Serial.begin(115200);
  // cekani na Serial port max. 3 s - bez PC (nabijecka, powerbanka) by jinak program nikdy nepokracoval
  while (!Serial && millis() < 3000)
  {
    delay(10);
  }

  Wire.begin(SDA, SCL);

  if (! sht4.begin())
  {
    Serial.println("SHT4x nenalezen");
    Serial.println("Zkontrolujte propojeni");
    while (1) delay(1);
  }

  sht4.setPrecision(SHT4X_HIGH_PRECISION); // nejvyssi rozliseni
  sht4.setHeater(SHT4X_NO_HEATER); // bez vnitrniho ohrevu

}

void loop() {
  sensors_event_t humidity, temp; // promenne vlhkost a teplota

  sht4.getEvent(&humidity, &temp);
  Serial.print("Teplota: "); Serial.print(temp.temperature); Serial.println(" degC");
  Serial.print("Vlhkost: "); Serial.print(humidity.relative_humidity); Serial.println("% rH");

  delay(1000);
}