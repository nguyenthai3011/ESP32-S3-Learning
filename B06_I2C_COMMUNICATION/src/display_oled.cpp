#include "display_oled.h"
#include "config.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

bool oledInit(uint8_t address) {
  return display.begin(SSD1306_SWITCHCAPVCC, address);
}

void oledShowMessage(const char* line1, const char* line2) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(line1);
  if (line2 && line2[0] != '\0') {
    display.println(line2);
  }
  display.display();
}

void oledShowSensorData(const SensorData& data) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println("ESP32-S3 MONITOR");

  display.setCursor(0, 16);
  display.print("Temp: ");
  display.print(data.temperature, 1);
  display.println(" C");

  display.setCursor(0, 30);
  display.print("Humi: ");
  display.print(data.humidity, 1);
  display.println(" %");

  display.setCursor(0, 44);
  display.print("Press: ");
  display.print(data.pressure, 1);
  display.println(" hPa");

  display.display();
}