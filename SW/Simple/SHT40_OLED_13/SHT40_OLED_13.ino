/*
* Example code for LaskaKit Smart WiFi Sensor ESP32-C3 - SHT40 version
* Values are sent to Serial Monitor and shown on OLED display
*
* Note: This code does NOT work on the STCC4 + SHT40 version of the board.
*       There the SHT40 is connected to the STCC4, not directly to the ESP32-C3.
*
* Board:   LaskaKit Smart WiFi Sensor ESP32-C3 (ESP32-C3-MINI-1-N4)
* Display: 1.3" OLED 128x64 SH1106, I2C (connected to uSUP connector) https://www.laskakit.cz/laskakit-oled-displej-128x64-1-3--i2c/
*
* Arduino IDE settings:
*   Board:              ESP32C3 Dev Module
*   USB CDC On Boot:    Enabled
*
* Library:
*           https://github.com/adafruit/Adafruit_SHT4X
*           https://github.com/adafruit/Adafruit-GFX-Library
*           https://github.com/adafruit/Adafruit_SH110X
*
*
* Made by laskakit.cz (c) 2026
*/


#include <Wire.h>
#include "Adafruit_SHT4x.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SDA     8
#define SCL     10

#define OLED_ADDR   0x3C

Adafruit_SHT4x sht4 = Adafruit_SHT4x();
Adafruit_SH1106G display = Adafruit_SH1106G(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  // cekani na Serial port max. 3 s - bez PC (nabijecka, powerbanka) by jinak program nikdy nepokracoval
  while (!Serial && millis() < 3000)
  {
    delay(10);
  }

  Wire.begin(SDA, SCL, 400000); // OLED i SHT40 na stejne I2C sbernici

  if (! display.begin(OLED_ADDR, true))
  {
    Serial.println("OLED nenalezen");
    Serial.println("Zkontrolujte propojeni");
    while (1) delay(1);
  }
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.display();

  if (! sht4.begin())
  {
    Serial.println("SHT4x nenalezen");
    Serial.println("Zkontrolujte propojeni");
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("SHT4x nenalezen");
    display.display();
    while (1) delay(1);
  }

  sht4.setPrecision(SHT4X_HIGH_PRECISION); // nejvyssi rozliseni
  sht4.setHeater(SHT4X_NO_HEATER); // bez vnitrniho ohrevu

}

void loop() {
  sensors_event_t humidity, temp; // promenne vlhkost a teplota

  sht4.getEvent(&humidity, &temp);

  // Serial Monitor
  Serial.print("Teplota: "); Serial.print(temp.temperature); Serial.println(" degC");
  Serial.print("Vlhkost: "); Serial.print(humidity.relative_humidity); Serial.println("% rH");

  // OLED
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Teplota:");
  display.setTextSize(2);
  display.setCursor(0, 12);
  display.print(temp.temperature, 1);
  display.println(" C");

  display.setTextSize(1);
  display.setCursor(0, 34);
  display.println("Vlhkost:");
  display.setTextSize(2);
  display.setCursor(0, 46);
  display.print(humidity.relative_humidity, 1);
  display.println(" %");

  display.display();

  delay(1000);
}