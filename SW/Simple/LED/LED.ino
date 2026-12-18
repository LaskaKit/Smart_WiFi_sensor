/*
 * Example code for the built-in RGB LED on LaskaKit Smart WiFi Sensor ESP32-C3
 * Cycles the on-board LED through red, green, blue and white
 *
 * Board:   LaskaKit Smart WiFi Sensor ESP32-C3
 *
 * Arduino IDE settings:
 *   Board:              ESP32C3 Dev Module
 *   USB CDC On Boot:    Enabled
 *
 * Library:
 * https://github.com/adafruit/Adafruit_NeoPixel
 *
 * Made by laskakit.cz (c) 2026
 */
 
#include <Adafruit_NeoPixel.h>

#define LED   9   // GPIO9 - SK6812 DIN (shared with FLASH button)

Adafruit_NeoPixel pixels = Adafruit_NeoPixel(1, LED, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  pixels.begin();
  pixels.setBrightness(10);
}

void loop() {

  pixels.setPixelColor(0, pixels.Color(255, 0, 0)); // R, G, B
  pixels.show();
  delay(1000);

  pixels.setPixelColor(0, pixels.Color(0, 255, 0)); // R, G, B
  pixels.show();
  delay(1000);

  pixels.setPixelColor(0, pixels.Color(0, 0, 255)); // R, G, B
  pixels.show();
  delay(1000);

  pixels.setPixelColor(0, pixels.Color(255, 255, 255)); // R, G, B
  pixels.show();
  delay(1000);
}