# B06 – I2C COMMUNICATION WITH ESP32-S3

## 1. Thông tin bài học

- **Tên bài:** Bài 06 – Giao tiếp I2C
- **Vi điều khiển:** ESP32-S3
- **Giao thức:** I2C (Inter-Integrated Circuit)
- **Mục tiêu:** Tìm hiểu và thực hành giao tiếp I2C giữa ESP32-S3 với các thiết bị ngoại vi.

## 2. Mục tiêu

Sau bài học, em có thể:

- Hiểu nguyên lý hoạt động của giao thức I2C.
- Phân biệt hai đường tín hiệu SDA và SCL.
- Hiểu Master, Slave và địa chỉ I2C.
- Sử dụng chương trình I2C Scanner để tìm thiết bị.
- Giao tiếp với OLED SSD1306 và cảm biến BME280.
- Đọc và hiển thị dữ liệu cảm biến.

## 3. Lý thuyết I2C

I2C là giao thức truyền thông nối tiếp đồng bộ, sử dụng hai đường tín hiệu:

| Tên chân | Chức năng |
|---|---|
| SDA | Serial Data – truyền dữ liệu |
| SCL | Serial Clock – truyền xung đồng hồ |

### Các thành phần trong giao tiếp I2C

- **Master:** Thiết bị điều khiển giao tiếp, trong bài này là ESP32-S3.
- **Slave:** Thiết bị phản hồi yêu cầu từ Master, ví dụ OLED và BME280.
- **Address:** Địa chỉ dùng để xác định từng thiết bị trên bus I2C.
- **Pull-up Resistor:** Điện trở kéo SDA và SCL lên mức logic cao.

## 4. Linh kiện sử dụng

| STT | Linh kiện | Chức năng |
|---|---|---|
| 1 | ESP32-S3 | Vi điều khiển chính |
| 2 | OLED SSD1306 | Hiển thị thông tin |
| 3 | BME280 | Đo nhiệt độ, độ ẩm, áp suất |
| 4 | Breadboard | Kết nối mạch |
| 5 | Jumper wires | Dây kết nối |

## 5. Sơ đồ kết nối

| ESP32-S3 | OLED SSD1306 | BME280 |
|---|---|---|
| 3V3 | VCC | VCC |
| GND | GND | GND |
| GPIO8 (SDA) | SDA | SDA |
| GPIO9 (SCL) | SCL | SCL |

**Lưu ý:** GPIO8 và GPIO9 là chân ví dụ. Cần kiểm tra pinout của board thực tế trước khi đấu nối.

### Hình ảnh mạch thực tế

![Circuit Diagram](images/circuit.png)

## 6. Thực hành 1 – I2C Scanner

### Mục đích

Viết chương trình để ESP32-S3 quét địa chỉ I2C và xác định các thiết bị đang kết nối trên bus.

### Kết quả

- Địa chỉ OLED thực tế: `[ĐIỀN KẾT QUẢ]`
- Địa chỉ BME280 thực tế: `[ĐIỀN KẾT QUẢ]`
- Tổng số thiết bị tìm thấy: `[ĐIỀN KẾT QUẢ]`

### Ảnh Serial Monitor

![I2C Scanner Result](images/i2c_scanner.png)

## 7. Thực hành 2 – Đọc dữ liệu BME280 và hiển thị OLED

### Dữ liệu cảm biến

| Thông số | Giá trị đo được |
|---|---|
| Nhiệt độ | `[ĐIỀN] °C` |
| Độ ẩm | `[ĐIỀN] %` |
| Áp suất | `[ĐIỀN] hPa` |

### Kết quả OLED

![OLED Result](images/oled_result.png)

## 8. Kết quả đạt được

- [ ] ESP32-S3 khởi tạo giao tiếp I2C thành công.
- [ ] I2C Scanner tìm thấy OLED.
- [ ] I2C Scanner tìm thấy BME280.
- [ ] Đọc được nhiệt độ từ BME280.
- [ ] Đọc được độ ẩm từ BME280.
- [ ] Đọc được áp suất từ BME280.
- [ ] Hiển thị dữ liệu lên OLED.

## 9. Khó khăn và cách khắc phục

| Vấn đề | Nguyên nhân | Cách khắc phục |
|---|---|---|
| Không tìm thấy thiết bị I2C | Sai dây SDA/SCL hoặc nguồn | Kiểm tra lại dây kết nối |
| OLED không hiển thị | Sai địa chỉ I2C | Kiểm tra địa chỉ bằng Scanner |
| BME280 không khởi tạo | Sai địa chỉ hoặc kết nối | Kiểm tra địa chỉ 0x76/0x77 và dây nối |
| Dữ liệu không ổn định | Kết nối không chắc chắn | Kiểm tra nguồn và dây jumper |

## 10. Kiến thức rút ra

Sau bài học, em hiểu được cách thức giao tiếp I2C giữa vi điều khiển và các thiết bị ngoại vi. Em đã biết cách sử dụng SDA, SCL, địa chỉ thiết bị và chương trình I2C Scanner để kiểm tra kết nối.

Đây là nền tảng để tiếp tục học các giao thức giao tiếp khác như SPI, UART và ứng dụng trong các hệ thống Embedded và IoT.

## 11. Cấu trúc thư mục

```text
B06_I2C_COMMUNICATION/
├── README.md
├── src/
│   ├── main.cpp
|   ├── config.h
|   ├── display_oled.h
|   ├── display_oled.cpp
|   ├── sensor_bme280.h
|   └── sensor_bme280.cpp
└── images/
    ├── circuit.png
    └── simulation.mp4
```

## 12. Tác giả

- **Họ và tên:** Nguyễn Đăng Thái
- **Repository:** ESP32-S3-Learning
- **Bài học:** B06 – I2C Communication