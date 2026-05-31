#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN   8   // WS2812 RGB LED on GPIO8
#define LED_COUNT 1

Adafruit_NeoPixel led(LED_COUNT, LED_PIN, NEO_RGB + NEO_KHZ800);

void setup() {
  led.begin();
  led.setBrightness(50); // 0-255, keep low to not blind yourself
}

void loop() {
  led.setPixelColor(0, led.Color(0, 255, 0)); // green on
  led.show();
  delay(500);

  led.setPixelColor(0, led.Color(0, 0, 0));   // off
  led.show();
  delay(500);
}
