#ifndef SENSOR_BME280_H
#define SENSOR_BME280_H

#include <Arduino.h>

// Gom 3 thông số vào 1 struct cho gọn
struct SensorData {
  float temperature;
  float humidity;
  float pressure;
};

// Khởi tạo cảm biến BME280
bool bmeInit(uint8_t address);

// Đọc toàn bộ dữ liệu từ cảm biến
SensorData bmeReadData();

#endif // SENSOR_BME280_H