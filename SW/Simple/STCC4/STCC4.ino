/*
* Example code for LaskaKit Smart WiFi Sensor ESP32-C3 - STCC4 + SHT40 version
* Measures CO2, temperature and humidity, values are sent to Serial Monitor
*
* Note: This code does NOT work on the SHT40-only version of the board.
*       Here the SHT40 is connected to the STCC4, which reads it and uses
*       the values for CO2 compensation. ESP32-C3 reads everything from the STCC4.
*
* Board:   LaskaKit Smart WiFi Sensor ESP32-C3 (ESP32-C3-MINI-1-N4)
*
* Arduino IDE settings:
*   Board:              ESP32C3 Dev Module
*   USB CDC On Boot:    Enabled
*
* Library:
*           https://github.com/Sensirion/arduino-i2c-stcc4
*           https://github.com/Sensirion/arduino-core
*
*
* Made by laskakit.cz (c) 2026
*/


#include <Wire.h>
#include <SensirionI2cStcc4.h>

#define SDA     8
#define SCL     10

#define STCC4_ADDR  0x64    // jumper STCC4_ADDR: GND = 0x64, VCC = 0x65

#ifdef NO_ERROR
#undef NO_ERROR
#endif
#define NO_ERROR 0

SensirionI2cStcc4 stcc4;

static char errorMessage[64];
static int16_t error;

void setup() {
  Serial.begin(115200);
  // cekani na Serial port max. 3 s - bez PC (nabijecka, powerbanka) by jinak program nikdy nepokracoval
  while (!Serial && millis() < 3000)
  {
    delay(10);
  }

  Wire.begin(SDA, SCL);

  stcc4.begin(Wire, STCC4_ADDR);

  // zastaveni pripadneho beziciho mereni
  error = stcc4.stopContinuousMeasurement();
  if (error != NO_ERROR)
  {
    Serial.println("STCC4 nenalezen");
    Serial.println("Zkontrolujte propojeni a adresu (0x64 / 0x65)");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
    while (1) delay(1);
  }

  // spusteni kontinualniho mereni (nova hodnota kazdou sekundu)
  error = stcc4.startContinuousMeasurement();
  if (error != NO_ERROR)
  {
    Serial.print("Chyba pri spusteni mereni: ");
    errorToString(error, errorMessage, sizeof errorMessage);
    Serial.println(errorMessage);
    while (1) delay(1);
  }
}

void loop() {
  int16_t co2 = 0;          // koncentrace CO2
  float temperature = 0.0;  // teplota z SHT40
  float humidity = 0.0;     // vlhkost z SHT40
  uint16_t status = 0;      // stav senzoru

  delay(1000);

  error = stcc4.readMeasurement(co2, temperature, humidity, status);
  if (error != NO_ERROR)
  {
    // pri neuspesnem cteni zkusit znovu po 150 ms
    delay(150);
    error = stcc4.readMeasurement(co2, temperature, humidity, status);
    if (error != NO_ERROR)
    {
      Serial.print("Chyba cteni: ");
      errorToString(error, errorMessage, sizeof errorMessage);
      Serial.println(errorMessage);
      return;
    }
  }

  Serial.print("CO2: ");     Serial.print(co2);         Serial.println(" ppm");
  Serial.print("Teplota: "); Serial.print(temperature); Serial.println(" degC");
  Serial.print("Vlhkost: "); Serial.print(humidity);    Serial.println("% rH");
  Serial.println();
}