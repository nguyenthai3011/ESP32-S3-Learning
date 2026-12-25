#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensor_bme280.h"
#include "display_oled.h"

void printSensorSerial(const SensorData& data) {
  Serial.println("----- SENSOR DATA -----");

  Serial.print("Temperature: ");
  Serial.print(data.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(data.humidity);
  Serial.println(" %");

  Serial.print("Pressure: ");
  Serial.print(data.pressure);
  Serial.println(" hPa");
}

void setup() {
  Serial.begin(115200);

  // Khởi tạo bus I2C dùng chung cho cả OLED và BME280
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!oledInit(OLED_ADDR)) {
    Serial.println("OLED not found!");
    while (true) delay(10);
  }

  if (!bmeInit(BME_ADDR)) {
    Serial.println("BME280 not found!");
    oledShowMessage("BME280 not found!");
    while (true) delay(10);
  }

  oledShowMessage("ESP32-S3 I2C", "System Ready");
  delay(1000);
}

void loop() {
  SensorData data = bmeReadData();

  printSensorSerial(data);
  oledShowSensorData(data);

  delay(READ_INTERVAL_MS);
}