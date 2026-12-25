#ifndef DISPLAY_OLED_H
#define DISPLAY_OLED_H

#include <Arduino.h>
#include "sensor_bme280.h"

// Khởi tạo OLED
bool oledInit(uint8_t address);

// Hiển thị thông báo (dùng lúc khởi động hoặc báo lỗi)
void oledShowMessage(const char* line1, const char* line2 = "");

// Hiển thị dữ liệu cảm biến
void oledShowSensorData(const SensorData& data);

#endif // DISPLAY_OLED_H