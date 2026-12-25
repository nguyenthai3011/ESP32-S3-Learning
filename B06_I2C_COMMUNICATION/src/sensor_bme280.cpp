#include "sensor_bme280.h"
#include <Adafruit_BME280.h>

static Adafruit_BME280 bme;

bool bmeInit(uint8_t address) {
  return bme.begin(address);
}

SensorData bmeReadData() {
  SensorData data;
  data.temperature = bme.readTemperature();
  data.humidity = bme.readHumidity();
  data.pressure = bme.readPressure() / 100.0F;
  return data;
}