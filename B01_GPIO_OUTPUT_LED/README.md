# BÀI 01 – ESP32-S3 GPIO OUTPUT: LED CONTROL

## 1. Mục tiêu bài học

- Hiểu kiến thức cơ bản về GPIO OUTPUT.
- Hiểu nguyên lý điều khiển thiết bị bằng tín hiệu HIGH và LOW.
- Biết sử dụng pinMode() và digitalWrite().
- Hiểu nguyên lý hạn dòng cho LED bằng điện trở.
- Biết sử dụng millis() để tạo chương trình không chặn (Non-blocking).

## 2. Công cụ và linh kiện

| Linh kiện | Số lượng | Thông số |
|---|---:|---|
| ESP32-S3 | 1 | Development Board |
| LED đỏ | 1 | Red LED |
| Điện trở | 1 | 330Ω |
| Breadboard | 1 | Breadboard |
| Dây nối | 3 | Jumper Wire |

Phần mềm:
- Cirkit Designer
- Arduino/C++ Firmware

## 3. Sơ đồ kết nối

| ESP32-S3 | Linh kiện |
|---|---|
| GPIO4 | Điện trở 330Ω |
| Điện trở 330Ω | Anode LED |
| Cathode LED | GND |

### Hình ảnh mạch

![Circuit Design](images/circuit.png)

### Kết quả mô phỏng

![Simulation Result](images/simulation.mp4)

## 4. Nguyên lý hoạt động

ESP32-S3 sử dụng GPIO4 làm chân OUTPUT để điều khiển LED.

- GPIO4 = HIGH: LED sáng.
- GPIO4 = LOW: LED tắt.

Điện trở 330Ω được mắc nối tiếp để hạn chế dòng điện chạy qua LED, tránh làm hỏng linh kiện.

### Tính toán điện trở

Áp dụng định luật Ohm:

R = (VGPIO - Vf) / ILED

Giả sử:
- VGPIO = 3.3V
- Vf = 2V
- ILED = 4mA

R = (3.3 - 2) / 0.004 = 325Ω

Chọn điện trở tiêu chuẩn gần nhất: 330Ω.

## 5. Kiến thức lập trình

Các hàm được sử dụng:

| Hàm | Chức năng |
|---|---|
| pinMode() | Cấu hình chân GPIO |
| digitalWrite() | Xuất tín hiệu HIGH/LOW |
| millis() | Đọc thời gian hoạt động |
| Serial.begin() | Khởi tạo giao tiếp Serial |
| Serial.println() | In dữ liệu lên Serial Monitor |

### Thuật toán

Sử dụng millis() để kiểm tra thời gian đã trôi qua.

Khi thời gian đạt ngưỡng:
1. Cập nhật thời gian trước đó.
2. Đảo trạng thái LED.
3. Xuất trạng thái mới ra GPIO4.
4. Tiếp tục vòng lặp.

## 6. Thực nghiệm và kết quả

### Thí nghiệm A

- Thời gian LED sáng: 200ms.
- Thời gian LED tắt: 800ms.
- Chu kỳ: 1000ms.
- Tần số: 1Hz.
- Duty Cycle: 20%.

### Thí nghiệm B

- Thời gian LED sáng: 1000ms.
- Thời gian LED tắt: 1000ms.
- Chu kỳ: 2000ms.
- Tần số: 0.5Hz.
- Duty Cycle: 50%.

| Thông số | Thí nghiệm A | Thí nghiệm B |
|---|---:|---:|
| ON_TIME | 200ms | 1000ms |
| OFF_TIME | 800ms | 1000ms |
| Chu kỳ | 1000ms | 2000ms |
| Tần số | 1Hz | 0.5Hz |
| Duty Cycle | 20% | 50% |

## 7. Kết quả thực tế

- Trạng thái LED: Hoạt động
- Serial Monitor: ESP32-S3 STARTED
    LED ON
    LED OFF
    LED ON
    LED OFF
    LED ON
    LED OFF
- Mô phỏng: Thành công

## 8. Kiến thức rút ra

Qua bài học, em hiểu được:
- GPIO OUTPUT dùng để điều khiển thiết bị bên ngoài.
- HIGH và LOW là hai trạng thái logic cơ bản.
- Điện trở hạn dòng giúp bảo vệ LED.
- millis() giúp xây dựng chương trình không chặn.
- Có thể điều khiển thời gian sáng và tắt độc lập.

## 9. Hướng phát triển

Ứng dụng kỹ thuật này trong:
- Điều khiển LED nhiều trạng thái.
- Điều khiển relay.
- Điều khiển động cơ bằng PWM.
- Xây dựng hệ thống đa tác vụ trên ESP32-S3.

## 10. Thông tin bài thực hành

- Chủ đề: Embedded Systems
- Vi điều khiển: ESP32-S3
- Công cụ mô phỏng: Cirkit Designer
- Ngôn ngữ lập trình: C++
- Trạng thái: [Hoàn thành]