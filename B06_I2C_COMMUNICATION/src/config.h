#ifndef CONFIG_H
#define CONFIG_H

// Chân I2C cho ESP32-S3
#define SDA_PIN 8
#define SCL_PIN 9

// Địa chỉ I2C
#define OLED_ADDR 0x3C
#define BME_ADDR  0x76

// Cấu hình màn hình OLED
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1

// Chu kỳ cập nhật (ms)
#define READ_INTERVAL_MS 1000

#endif // CONFIG_H