# BÀI 02 – ESP32-S3 GPIO INPUT: PUSH BUTTON & DEBOUNCING

## 1. Mục tiêu bài học

- Hiểu nguyên lý GPIO INPUT.
- Phân biệt Pull-up và Pull-down.
- Sử dụng INPUT_PULLUP.
- Biết đọc trạng thái nút nhấn bằng digitalRead().
- Hiểu hiện tượng dội phím (Button Debouncing).
- Xây dựng chương trình bật/tắt LED bằng nút nhấn.
- Sử dụng millis() để chống dội phím mà không sử dụng delay().

## 2. Công cụ và linh kiện

| Linh kiện | Số lượng | Thông số |
|---|---:|---|
| ESP32-S3 | 1 | Development Board |
| LED đỏ | 1 | Red LED |
| Điện trở | 1 | 330Ω |
| Push Button | 1 | Nút nhấn |
| Breadboard | 1 | Breadboard |
| Dây nối | Theo nhu cầu | Jumper Wire |

Phần mềm:
- Cirkit Designer
- Arduino/C++

## 3. Sơ đồ kết nối

| ESP32-S3 | Kết nối |
|---|---|
| GPIO4 | Điện trở 330Ω và Anode LED |
| Cathode LED | GND |
| GPIO5 | Một chân nút nhấn |
| GND | Chân còn lại của nút nhấn |

Cấu hình GPIO5:

INPUT_PULLUP

Không cần thêm điện trở Pull-up ngoài vì ESP32-S3 sử dụng điện trở kéo lên nội bộ.

### Hình ảnh sơ đồ mạch

![Circuit Design](images/circuit.png)

### Kết quả mô phỏng

![Simulation Result](images/simulation.mp4)

## 4. Nguyên lý hoạt động Pull-up

Khi cấu hình:

pinMode(BUTTON_PIN, INPUT_PULLUP);

GPIO được kéo lên mức HIGH thông qua điện trở nội bộ.

Khi không nhấn nút:
- GPIO5 = HIGH.

Khi nhấn nút:
- GPIO5 được nối với GND.
- GPIO5 = LOW.

Bảng trạng thái:

| Trạng thái nút | GPIO5 |
|---|---|
| Không nhấn | HIGH |
| Đang nhấn | LOW |

Đây là phương pháp điều khiển Active LOW.

## 5. Kiến thức về Button Debouncing

Button Bouncing là hiện tượng tiếp điểm cơ khí dao động nhanh khi nhấn hoặc thả nút.

Điều này có thể khiến vi điều khiển đọc nhầm nhiều lần nhấn dù người dùng chỉ nhấn một lần.

### Phương pháp xử lý

Sử dụng Software Debouncing.

Thời gian xác nhận tín hiệu ổn định:

DEBOUNCE_TIME = 50ms

Thuật toán:
1. Đọc trạng thái nút nhấn.
2. Phát hiện sự thay đổi tín hiệu.
3. Ghi nhận thời điểm thay đổi bằng millis().
4. Chờ ít nhất 50ms.
5. Xác nhận trạng thái nút mới.
6. Chỉ xử lý một lần khi phát hiện cạnh nhấn hợp lệ.

## 6. Thuật toán điều khiển

- Ban đầu LED tắt.
- Khi nhấn nút lần thứ nhất: LED bật.
- Khi nhấn nút lần thứ hai: LED tắt.
- Khi giữ nút: LED không liên tục thay đổi trạng thái.
- Khi nhấn nút liên tiếp: mỗi lần nhấn hợp lệ chỉ tạo một lần đảo trạng thái.

## 7. Các hàm lập trình sử dụng

| Hàm/biến | Chức năng |
|---|---|
| pinMode() | Cấu hình GPIO |
| INPUT_PULLUP | Bật điện trở kéo lên nội bộ |
| digitalRead() | Đọc trạng thái nút |
| digitalWrite() | Điều khiển LED |
| millis() | Đọc thời gian |
| DEBOUNCE_TIME | Khoảng thời gian chống dội |
| lastDebounceTime | Thời điểm thay đổi gần nhất |
| ledState | Trạng thái hiện tại của LED |

## 8. Thử nghiệm và kết quả

| Thử nghiệm | Kết quả mong đợi | Kết quả thực tế |
|---|---|---|
| Không nhấn nút | LED tắt | Ổn |
| Nhấn lần 1 | LED bật | Ổn |
| Nhấn lần 2 | LED tắt | Ổn  |
| Giữ nút 3 giây | LED giữ nguyên trạng thái |  Ổn |
| Nhấn 5 lần | LED đổi trạng thái 5 lần | Ổn |

### Video kết quả

![Button Test](images/simulation.mp4)

## 9. Kiến thức rút ra

Sau bài học, em hiểu:
- GPIO INPUT nhận tín hiệu từ bên ngoài.
- Pull-up giúp tránh trạng thái Floating.
- INPUT_PULLUP tạo mức HIGH mặc định.
- Khi nhấn nút nối xuống GND, GPIO nhận LOW.
- Button Debouncing giúp loại bỏ các lần chuyển trạng thái giả do tiếp điểm cơ khí.
- millis() cho phép triển khai Debouncing mà không chặn chương trình.

## 10. Hướng phát triển

Kiến thức này có thể ứng dụng vào:
- Bàn phím điều khiển thiết bị.
- Hệ thống bật/tắt đèn thông minh.
- Bảng điều khiển máy móc.
- Hệ thống Menu trên màn hình OLED.
- Nút nhấn cấu hình thiết bị IoT.

## 11. Thông tin bài thực hành

- Chủ đề: Embedded Systems
- Vi điều khiển: ESP32-S3
- Công cụ mô phỏng: Cirkit Designer
- Ngôn ngữ lập trình: C++
- Trạng thái: [Hoàn thành]