# BÀI 04 – ESP32-S3: PWM ADVANCED & SERVO CONTROL

**Họ và tên:** Nguyễn Đăng Thái  
**Development Board:** ESP32-S3  
**Chủ đề:** ADC – Analog Input – PWM  
**Công cụ:** Arduino IDE / Cirkit Designer  
**Trình độ:** Intermediate

---

## 1. MỤC TIÊU BÀI HỌC

Sau bài này, em cần:

- Hiểu sâu hơn về PWM.
- Phân biệt PWM điều khiển LED và PWM điều khiển Servo.
- Hiểu tần số (Frequency), chu kỳ (Period) và độ rộng xung (Pulse Width).
- Điều khiển Servo SG90 bằng ESP32-S3.
- Kết hợp ADC với PWM để điều khiển góc Servo.
- Biết cách cấp nguồn và nối mass đúng cho động cơ.
- Tổ chức code theo hướng dễ mở rộng thành sản phẩm Embedded.

## 2. DANH SÁCH LINH KIỆN

- ESP32-S3
- Servo SG90
- Biến trở 10kΩ
- Nguồn 5V ổn định

## 3. SƠ ĐỒ KẾT NỐI

### 3.1. Sơ đồ mạch

![Circuit Diagram](images/circuit.png)

### 3.2. Bảng kết nối

| Linh kiện | Chân ESP32-S3 |
|---|---|
| Biến trở chân ngoài 1 | 3V3 |
| Biến trở chân ngoài 2 | GND |
| Biến trở chân giữa | GPIO1 |
| Servo dây cam/vàng | GPIO4 |
| Servo dây đỏ | Nguồn 5V |
| Servo dây nâu/đen | GND |
| GND nguồn ngoài | GND ESP32-S3 |

### 3.3. Nguyên lý hoạt động

Biến trở 10k22
Tạo điện áp analog      
        ||
        \/
ESP32-S3 ADC
Đọc giá trị 0-4095
        ||
        \/
Xử lý dữ liệu
Chuyển ADC thành góc 0-180°
        ||
        \/
PWM 50Hz - GPIO4
Phát xung điều khien Servo
        ||
        \/
Servo SG90
Quay đến góc tương ứng

## 4. Kiến thức lý thuyết

### 4.1. Khái niệm Frequency, Period, Pulse Width.

* **Frequency (Tần số):** Số chu kỳ xung lặp lại trong 1 giây, đơn vị là **Hz**. Với Servo tiêu chuẩn (như SG90), tần số điều khiển là **50Hz** (tức 50 xung mỗi giây).
* **Period (Chu kỳ):** Khoảng thời gian để hoàn thành 1 chu kỳ xung đầy đủ, tính bằng công thức $T = \frac{1}{f}$. Với tần số 50Hz, chu kỳ là $T = \frac{1}{50} = 0.02\text{ s} = 20\text{ ms}$ (**20000 µs**).
* **Pulse Width (Độ rộng xung):** Khoảng thời gian tín hiệu ở mức cao (`HIGH`) trong một chu kỳ, đơn vị thường dùng là **µs** (micro giây). Độ rộng xung quyết định trực tiếp góc quay của trục Servo:
  * **1000 µs** (hoặc ~500 µs tùy loại): Góc **0°**
  * **1500 µs**: Góc **90°**
  * **2000 µs** (hoặc ~2400 µs tùy loại): Góc **180°**

| Thông số | Ký hiệu | Giá trị (Servo SG90) | Ý nghĩa |
| :--- | :---: | :---: | :--- |
| **Frequency** | $f$ | 50 Hz | Số xung lặp lại trong 1 giây |
| **Period** | $T$ | 20 ms (20000 µs) | Thời gian của 1 chu kỳ xung |
| **Pulse Width** | $t_{on}$ | 1000 – 2000 µs *(thực tế: 500 – 2400 µs)* | Thời gian mức cao quyết định góc quay |

### 4.2. SỰ KHÁC NHAU GIỮA PWM LED VÀ PWM SERVO

Cả hai đều sử dụng tín hiệu **PWM (Pulse Width Modulation)**, nhưng mục đích sử dụng và cách mạch điện đọc tín hiệu hoàn toàn khác nhau:

| Tiêu chí | PWM LED | PWM Servo (ví dụ SG90) |
| :--- | :--- | :--- |
| **Mục đích** | Điều chỉnh **độ sáng** (năng lượng trung bình cấp cho LED) | Điều khiển **góc quay** chính xác của trục động cơ |
| **Tần số (Frequency)** | Linh hoạt, thường cao (**500 Hz – 5 kHz**) để mắt người không thấy nhấp nháy | Bắt buộc cố định (**50 Hz** – chu kỳ **20 ms / 20000 µs**) |
| **Đại lượng điều khiển** | **Duty Cycle (%)** từ 0% đến 100% | **Độ rộng xung (Pulse Width)** tính bằng **µs** |
| **Dải hoạt động** | 0% (tắt) → 50% (sáng vừa) → 100% (sáng tối đa) | **500 – 2400 µs** *(tiêu chuẩn: 1000 – 2000 µs)* tương ứng **0° – 180°** |
| **Cơ chế phản hồi** | Mắt người cảm nhận độ sáng trung bình | Mạch điều khiển bên trong Servo đo độ rộng xung mức `HIGH` để xoay trục |
| **Độ phân giải (ESP32-S3)** | Thường dùng **8-bit** (0–255) là đủ mượt | Nên dùng **12-bit đến 14-bit** để tính độ rộng xung chính xác theo µs |

### Tóm tắt ngắn gọn
* **PWM LED** chỉ quan tâm đến **tỷ lệ phần trăm thời gian bật (Duty Cycle)** trong 1 chu kỳ.
* **PWM Servo** chỉ quan tâm đến **thời gian thực tế mức cao (Pulse Width)** kéo dài bao nhiêu micro giây (µs) ở tần số cố định 50 Hz.

### 4.3. CÁCH TÍNH DUTY CYCLE CHO SERVO

**Duty Cycle** là tỷ lệ phần trăm thời gian tín hiệu ở mức cao (`HIGH`) trong một chu kỳ xung PWM:

$$\text{Duty Cycle (\%)} = \frac{t_{on}}{T} \times 100\%$$

Trong đó:
* $t_{on}$ (**Pulse Width**): Độ rộng xung mức cao (đơn vị: µs).
* $T$ (**Period**): Chu kỳ xung. Với Servo ở tần số 50 Hz, $T = 20\text{ ms} = 20000\text{ µs}$.

### Quy đổi sang giá trị Duty trên ESP32-S3 (LEDC)
Hàm `ledcWrite(pin, duty)` không nhận đơn vị `%` hay `µs`, mà nhận một **số nguyên** nằm trong khoảng từ `0` đến `maxDuty`. Với độ phân giải **14-bit** (`PWM_RESOLUTION = 14`):

$$\text{maxDuty} = 2^{14} - 1 = 16383$$

$$\text{duty} = \frac{\text{pulseUs} \times \text{maxDuty}}{20000}$$

Đây chính là công thức trong hàm `pulseToDuty()` của code:
```cpp
const uint32_t maxDuty = (1UL << PWM_RESOLUTION) - 1;
return (uint32_t)((uint64_t)pulseUs * maxDuty / 20000);
```

## 5. Giải thích code Và hàm ledc

Code sử dụng thư viện phần cứng **LEDC** (có sẵn trên Arduino ESP32 Core 3.x) để xuất xung PWM điều khiển Servo:

* `analogReadResolution(12)`: Cấu hình ADC đọc 12-bit (dải `0 – 4095`).
* `ledcAttach(SERVO_PIN, PWM_FREQ, PWM_RESOLUTION)`: Gắn chân `GPIO4` vào bộ tạo xung PWM ở tần số `50 Hz`, độ phân giải `14-bit` (mức tối đa trên ESP32-S3).
* `pulseToDuty(pulseUs)`: Chuyển độ rộng xung (`µs`) sang giá trị số nguyên `duty` theo công thức:
  $$\text{duty} = \frac{\text{pulseUs} \times (2^{14} - 1)}{20000}$$
* `ledcWrite(SERVO_PIN, duty)`: Xuất xung PWM ra chân `GPIO4` để Servo quay.
* **Đọc trung bình & `millis()`**: Lấy trung bình 10 mẫu ADC mỗi 50 ms để giảm nhiễu và không dùng `delay()` làm treo chương trình.

## 6. BẢNG KẾT QUẢ 3 GÓC SERVO

| Vị trí biến trở | Giá trị ADC | Góc Servo | Độ rộng xung ($t_{on}$) | Duty Cycle | Giá trị `duty` (14-bit) | Hình ảnh minh họa |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **0%** | ~0 | **0°** | 1000 µs | 5.0% | 819 | `images/servo_0_degree.png` |
| **50%** | ~2002 | **90°** | 1500 µs | 7.5% | 1228 | `images/servo_90_degree.png` |
| **100%** | ~4004 | **180°** | 2000 µs | 10.0% | 1638 | `images/servo_180_degree.png` |

## 7. PHÂN TÍCH LỖI SERVO VÀ VẤN ĐỀ NGUỒN ĐIỆN

* **Lỗi `PWM INIT FAILED`:** Do đặt `PWM_RESOLUTION` là `16`. Trên ESP32-S3, phần cứng LEDC chỉ hỗ trợ tối đa **14-bit** → sửa thành `14`.
* **Sai số góc (0% không ra đúng 0° hoặc 180°):** Do ADC của ESP32-S3 sụt áp nhẹ ở biên (đọc max `4004` thay vì `4095`). Khắc phục bằng cách hiệu chỉnh lại `ADC_MAX` trong code theo giá trị thực tế trên Serial.
* **Servo bị rung / kêu rè ở vị trí tĩnh:** Do nhiễu tín hiệu ADC khiến góc dao động ±1°. Thực tế nên thêm **vùng chết (deadband)** `>= 2°` mới cập nhật góc quay.
* **Vấn đề nguồn điện:** Servo có dòng đỉnh lớn (500 mA – 1 A). Bắt buộc cấp **nguồn 5V riêng** cho Servo, **không** dùng chung 5V từ cổng USB của ESP32-S3 để tránh sụt áp gây reset board. Luôn **nối chung GND** giữa nguồn 5V và ESP32-S3.

## 8. KẾT LUẬN VÀ ỨNG DỤNG THỰC TẾ

* **Kết luận:** Nắm vững cách cấu hình PWM trên ESP32-S3 bằng bộ LEDC (Core 3.x), cách quy đổi từ giá trị Analog (ADC) sang góc quay Servo thông qua độ rộng xung (`µs`) và cách xử lý sai số biên / nguồn cấp độc lập.
* **Ứng dụng thực tế:**
  * Cơ cấu lái, khớp tay máy robot mini, gimbal camera 2 trục.
  * Hệ thống cửa tự động, rào chắn (barrier), van điều tiết nước/gió.
  * Cơ cấu xoay cảm biến (siêu âm, hồng ngoại, cảm biến lửa) quét góc trong các hệ thống IoT thông minh.