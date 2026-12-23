# BÀI 03 – ESP32-S3 ADC: ANALOG INPUT & PWM LED CONTROL

**Họ và tên:** Nguyễn Đăng Thái  
**Development Board:** ESP32-S3  
**Chủ đề:** ADC – Analog Input – PWM  
**Công cụ:** Arduino IDE / Cirkit Designer  
**Trình độ:** Intermediate

---

## 1. MỤC TIÊU BÀI HỌC

Sau bài học, em hướng đến các mục tiêu:

- Hiểu sự khác nhau giữa tín hiệu Analog và Digital.
- Hiểu nguyên lý hoạt động của ADC.
- Hiểu độ phân giải ADC 12-bit trên ESP32-S3.
- Biết đọc tín hiệu analog từ biến trở.
- Biết chuyển đổi giá trị ADC thành điện áp.
- Biết sử dụng PWM để điều khiển độ sáng LED.
- Biết xử lý nhiễu bằng phương pháp lấy trung bình nhiều mẫu.

## 2. DANH SÁCH LINH KIỆN

| STT | Linh kiện | Số lượng | Chức năng |
|---|---|---|---|
| 1 | ESP32-S3 | 1 | Vi điều khiển |
| 2 | Biến trở 10kΩ | 1 | Tạo điện áp analog |
| 3 | LED đỏ | 1 | Hiển thị độ sáng |
| 4 | Điện trở 330Ω | 1 | Hạn dòng LED |
| 5 | Breadboard | 1 | Kết nối mạch |
| 6 | Dây Jumper | 7 | Kết nối linh kiện |

## 3. SƠ ĐỒ KẾT NỐI

### 3.1. Sơ đồ mạch

![Circuit Diagram](images/circuit.png)

### 3.2. Bảng kết nối

| Linh kiện | Chân ESP32-S3 |
|---|---|
| Biến trở chân ngoài 1 | 3V3 |
| Biến trở chân ngoài 2 | GND |
| Biến trở chân giữa | GPIO1 |
| Anode LED | GPIO4 qua điện trở 330Ω |
| Cathode LED | GND |

### 3.3. Nguyên lý kết nối

- Biến trở được mắc như bộ chia điện áp: hai chân ngoài nối lần lượt với 3V3 và GND, còn chân giữa (wiper) nối với GPIO1. Khi xoay núm, wiper thay đổi vị trí trên điện trở nên điện áp tại đó thay đổi trong khoảng gần 0–3,3 V.
- ESP32 đọc điện áp này qua ngõ vào analog GPIO1. Có thể dùng analogReadMilliVolts(1) để lấy giá trị điện áp theo millivolt, rồi in ra Serial Monitor hoặc dùng làm đầu vào cho chương trình. Ngược lại, analogRead(1) trả về giá trị ADC; giá trị này thay đổi theo núm vặn nhưng không nên quy đổi tuyến tính trực tiếp thành điện áp trên ESP32-S3.

## 4. KIẾN THỨC LÝ THUYẾT

### 4.1. Phân biệt Analog và Digital

**Analog:**

- Analog là tín hiệu có giá trị thay đổi liên tục trong một khoảng, thay vì chỉ có hai trạng thái như bật/tắt. Ví dụ thực tế: độ sáng của ánh sáng, âm lượng âm thanh hoặc vị trí núm xoay của biến trở đều có thể thay đổi dần.
- Trong mạch này, biến trở tạo ra điện áp thay đổi liên tục tại chân giữa; ESP32 đọc điện áp đó ở GPIO1 bằng bộ chuyển đổi analog-sang-số (ADC).

**Digital:**

- Digital (tín hiệu số) biểu diễn thông tin bằng các mức rời rạc, thường là hai trạng thái 0 và 1 — chẳng hạn mức LOW và mức HIGH. Ví dụ thực tế: công tắc đèn ở trạng thái tắt/bật hoặc tín hiệu nút nhấn được vi điều khiển đọc là nhấn/không nhấn.

**Sự khác nhau:**

- Analog thay đổi liên tục trong một khoảng giá trị, như điện áp thay đổi khi xoay biến trở. Digital chỉ nhận các mức rời rạc—thường là 0 hoặc 1, tương ứng với LOW/HIGH—như tín hiệu từ nút nhấn. ESP32 có thể dùng ADC để chuyển tín hiệu analog thành số để xử lý; tín hiệu digital vốn đã biểu diễn các trạng thái rời rạc.

### 4.2. ADC là gì?

- ADC (Analog-to-Digital Converter, bộ chuyển đổi tương tự–số) biến điện áp analog liên tục thành một con số mà vi điều khiển có thể xử lý. Biến trở tạo ra điện áp thay đổi ở chân giữa; ESP32 cần ADC để đo điện áp đó và biểu diễn nó dưới dạng số. Với ESP32-S3 này, dùng analogReadMilliVolts() để đọc điện áp theo millivolt.

### 4.3. Độ phân giải ADC 12-bit

Công thức:

2^12 = 4096 mức

Giá trị ADC:

0 – 4095

**Câu hỏi:**

"Tại sao ADC 12-bit có 4096 mức nhưng giá trị lớn nhất chỉ là 4095?"

- Vì 12 bit tạo ra (2^{12} = 4096) mã số, nhưng các mã được đánh số bắt đầu từ 0. Do đó, dãy giá trị là 0 đến 4095 — tổng cộng vẫn có 4096 mức.
- Ví dụ, giống như có 10 ngăn được đánh số từ 0 đến 9: số lớn nhất là 9, nhưng có 10 ngăn. Với ADC, 4095 là mã đầu ra lớn nhất, không phải số lượng mức.

### 4.4. Công thức chuyển ADC sang điện áp

Công thức lý tưởng:

V = (ADC / 4095) × 3.3

Ví dụ:

Nếu ADC = 2048:

V = (2048 / 4095) × 3.3

Kết quả xấp xỉ 1.65V.

**Câu hỏi:**

[ĐIỀN: Giải thích tại sao khi ADC tăng thì điện áp tính được cũng tăng.]

- Khi điện áp ở chân giữa của biến trở tăng so với GND, ADC thường tạo ra mã số lớn hơn để biểu diễn mức điện áp cao hơn. Vì vậy, giá trị điện áp suy ra cũng tăng. Trên ESP32-S3, quan hệ này không hoàn toàn tuyến tính; dùng analogReadMilliVolts() để đọc điện áp theo millivolt thay vì tự quy đổi mã ADC theo tỉ lệ tuyến tính đơn giản.

### 4.5. PWM là gì?

[ĐIỀN: PWM là gì? Duty Cycle có ý nghĩa như thế nào?]

- PWM (điều chế độ rộng xung) là cách tạo tín hiệu bật/tắt rất nhanh để điều khiển công suất trung bình, chẳng hạn làm LED trông sáng mờ hơn hoặc sáng hơn.
- Duty Cycle là phần trăm thời gian tín hiệu ở mức bật trong mỗi chu kỳ. Ví dụ, duty cycle 25% nghĩa là tín hiệu bật trong một phần tư chu kỳ; 75% nghĩa là bật lâu hơn nên tải thường nhận công suất trung bình lớn hơn. Với LED, duty cycle cao hơn thường làm LED sáng hơn.

Công thức:

Duty Cycle = (TON / T) × 100%

| Giá trị PWM | Duty Cycle |
|---|---|
| 0 | 0% |
| 64 | 25% |
| 128 | 50% |
| 192 | 75% |
| 255 | 100% |

## 5. CHƯƠNG TRÌNH ĐIỀU KHIỂN

File chương trình: `main.cpp`

[ĐIỀN: Giải thích chức năng chính của chương trình.]

- Chương trình đọc điện áp từ chân giữa của biến trở tại GPIO1 khoảng mỗi 100 ms. Mỗi lần đọc, chương trình lấy trung bình 10 mẫu ADC và 10 mẫu điện áp, rồi ánh xạ giá trị ADC sang mức PWM từ 0 đến 255 để điều chỉnh độ sáng LED ở GPIO4. Các giá trị ADC, điện áp (mV) và PWM được in ra Serial Monitor ở tốc độ 115200 baud.
- Nói ngắn gọn: xoay biến trở để thay đổi điện áp đọc được, từ đó thay đổi độ sáng LED.

### 5.1. Các hàm quan trọng

| Hàm | Chức năng |
|---|---|
| analogRead() | Đọc giá trị ADC |
| analogReadMilliVolts() | Đọc điện áp theo mV |
| analogReadResolution() | Thiết lập độ phân giải ADC |
| map() | Chuyển đổi khoảng giá