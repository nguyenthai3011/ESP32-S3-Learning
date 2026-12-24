# BÀI 05 – ESP32-S3 GPIO INTERRUPT

## 1. Thông tin bài học
- Vi điều khiển: ESP32-S3
- Ngôn ngữ: C++
- Chủ đề: GPIO Interrupt & Debouncing
- Môi trường: Arduino IDE / Cirkit Designer

## 2. Mục tiêu
- Tìm hiểu Hardware Interrupt.
- Phân biệt Polling và Interrupt.
- Thực hành External GPIO Interrupt.
- Tìm hiểu ISR và volatile.
- Xử lý hiện tượng Button Debouncing.

## 3. Danh sách linh kiện
| STT | Linh kiện | Số lượng |
|---|---|---|
| 1 | ESP32-S3 | 1 |
| 2 | Push Button | 1 |
| 3 | LED | 1 |
| 4 | Điện trở 220Ω | 1 |
| 5 | Breadboard | 1 |

## 4. Sơ đồ kết nối
- Button → GPIO5 và GND.
- LED → GPIO6 qua điện trở 220Ω.
- GPIO sử dụng INPUT_PULLUP.

![Circuit](images/circuit.png)

## 5. Kiến thức lý thuyết

### 5.1. Interrupt là gì?

- Interrupt có nghĩa là ngắt
- Thay vì esp32 kiểm tra nút bấm liên tục, thì esp32 sẽ làm việc như bình thường chỉ khi bấm nút thì esp32 sẽ ngắt và cpu chỉ thực hiện sự việc bấm nút đó gọi là ISR

### 5.2. Phân biệt Polling và Interrupt

- Polling thì liên tục chủ động kiểm tra 
- Interrupt thì chỉ làm khi có phần cứng thông báo

### 5.3. ISR là gì?

- Là hàm được thực hiện sảy ra khi ngắt

- Ví dụ:
void buttonISR() {

// Xu ly su kien ngat

}

- Chú ý cần nhớ:
+ Thực hiện càng nhanh càng tốt.
+ Không sử dụng delay().
+ Không gọi Serial.println().
+ Hạn chế thực hiện các phép tính phức tạp.
+ Không xử lý các tác vụ mất nhiều thời gian.
+ Chỉ ghi nhận sự kiện, sau đó xử lý trong loop().

### 5.4. volatile có tác dụng gì?

- Yêu cầu trình biên dịch không giả định rằng giá trị biến luôn giữ nguyên giữa các lần truy cập.
- Ghi nhớ: volatile không tự đảm bảo tính nguyên tử (atomic) và không thay thế cơ chế đồng bộ khi cần thiết.

### 5.5. Button Debouncing là gì?

- Là hiện tượng dội phím cơ học, khi bấm một lần có thể kim loại trong nút đó kh ổn định sẽ gửi tín hiệu HIGH -> LOW -> HIGH -> LOW liên tục trong 1 lần nhấn
- Giải pháp: sử dụng kỹ thuật Software Debouncing
+ Khi ISR phát hiện sự kiện, ghi nhận cờ ngắt.
+ Chương trình chính chờ khoảng 30ms.
+ Kiểm tra lại trạng thái nút.
+ Nếu nút vẫn đang được nhấn, xác nhận đây là một lần nhấn hợp lệ.
+ Thực hiện điều khiển LED.
- Điểm quan trọng: Chúng ta không dùng delay(30) mà sử dụng millis() để chương trình không bị chặn.

## 6. Phân tích chương trình
- attachInterrupt() có nhiệm vụ gì? 
+ Hàm này dùng để đăng ký một ngắt phần cứng (External GPIO Interrupt) cho một chân GPIO cụ
thể. 
Cụ thể trong bài: `` attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING); ``
+ Nó bảo với ESP32-S3 rằng: "Hãy theo dõi chân GPIO 5 (BUTTON_PIN). Bất cứ khi nào xuất hiện sườn xuống (FALLING), hãy tạm dừng công việc hiện tại và nhảy vào chạy hàm buttonISR()."

- FALLING có ý nghĩa gì?
+ Là điều kiện kích hoạt ngắt khi tín hiệu điện chuyển từ mức cao xuống mức thấp (HIGH → LOW).
+ Trong mạch của bài, chân GPIO 5 được cấu hình INPUT_PULLUP (nên bình thường không nhấn nút sẽ ở mức HIGH).
+ Khi bạn nhấn nút, chân GPIO 5 bị nối xuống GND (chuyển sang mức LOW).
+ Khoảnh khắc chuyển từ HIGH → LOW chính là cạnh xuống (FALLING), và ngắt sẽ kích hoạt đúng lúc bạn bắt đầu nhấn nút.

- Tại sao ISR chỉ đặt cờ sự kiện?
+ Vì `` buttonInterruptFlag = true `` phải chạy cực kỳ nhanh và không được làm gián đoạn hệ thống quá lâu.

- Tại sao xử lý LED trong loop()?
+ Vì loop() là luồng chương trình chính, nơi an toàn và thoải mái về thời gian để xử lý các tác vụ phức tạp hơn như:
    * Chống dội phím (chờ 30ms rồi kiểm tra lại trạng thái nút).
    * Đảo trạng thái LED (digitalWrite).
    * Tăng biến đếm (pressCount++), điều khiển Servo.
    * In dữ liệu ra Serial Monitor (Serial.println).

- millis() giúp chống dội phím như thế nào?
+ Nút nhấn cơ học khi bấm thường bị rung tiếp điểm (HIGH → LOW → HIGH → LOW) trong vài mili giây. Thay vì dùng delay(30) (làm đóng băng toàn bộ CPU, không làm được việc khác), millis() giúp chống dội phím không chặn (non-blocking):
    * Ngay khi nhận cờ ngắt từ ISR, chương trình lưu lại mốc thời gian bắt đầu: debounceStart = millis(); và bật cờ debouncePending = true;.
    * Trong các vòng lặp sau, ESP32 vẫn tiếp tục làm việc bình thường và liên tục kiểm tra xem đã trôi qua đủ 30ms chưa: ``millis() - debounceStart >= DEBOUNCE_TIME ``
    * Khi đã đủ 30ms (tiếp điểm đã ổn định), chương trình mới đọc lại digitalRead(BUTTON_PIN) == LOW. Nếu nút vẫn đang được nhấn thì mới xác nhận là 1 lần nhấn hợp lệ và xử lý LED/bộ đếm.

## 7. Kết quả thực nghiệm

| Thí nghiệm | Kết quả |
|---|---|
| Nhấn lần 1 | Ổn |
| Nhấn lần 2 | Ổn |
| Nhấn 10 lần | Ổn |
| Giữ nút 5 giây | Ổn |

## 8. So sánh thời gian Debounce

| Debounce | Kết quả |
|---|---|
| 1ms | Ổn |
| 30ms | Ổn |
| 100ms | Ổn |

## 9. Câu hỏi tư duy

1. Tại sao không nên sử dụng Serial.println() trong ISR?

Trả lời: là hàm tốn thời gian và sử dụng cơ chế ngắt nội bộ của riêng nó. Gọi nó trong ISR sẽ làm chậm hệ thống, có thể gây xung đột ngắt, treo vi điều khiển hoặc lỗi reset (Guru Meditation Error).

2. Tại sao volatile cần thiết khi biến được sử dụng trong cả ISR và loop()?

Trả lời: Vì trình biên dịch có thể tối ưu hóa code bằng cách lưu tạm giá trị biến vào thanh ghi CPU và bỏ qua việc đọc lại từ RAM. Từ khóa volatile buộc chương trình luôn đọc/ghi trực tiếp từ RAM vì biến có thể bị thay đổi bất ngờ bởi ISR ngoài luồng chạy chính.

3. Nếu không sử dụng Debouncing, hệ thống có thể gặp vấn đề gì?

Trả lời: Do tiếp điểm cơ học của nút nhấn bị rung khi đóng/mở, tín hiệu sẽ dao động HIGH ↔ LOW nhiều lần trong vài mili giây. Vi điều khiển sẽ hiểu nhầm một lần nhấn thành nhiều lần nhấn liên tiếp, làm LED bật/tắt loạn xạ hoặc bộ đếm nhảy sai giá trị.

4. Interrupt có phải lúc nào cũng tốt hơn Polling không? Vì sao?

Trả lời: Không. Interrupt tốt cho các sự kiện ngẫu nhiên, cần phản hồi nhanh và hiếm khi xảy ra. Tuy nhiên, nếu tín hiệu thay đổi liên tục với tần số quá cao hoặc có nhiễu mạnh, Interrupt sẽ liên tục ngắt CPU, gây quá tải (interrupt storm) và làm chương trình chính bị trì trệ. Trong các trường hợp đơn giản hoặc đọc định kỳ, Polling vẫn an toàn và dễ kiểm soát hơn.

5. Nếu sử dụng Interrupt để điều khiển Servo, tại sao nên xử lý việc điều khiển Servo trong loop() thay vì ISR?

Trả lời: Vì việc điều khiển Servo (cập nhật PWM, tính toán góc/độ rộng xung, hoặc chờ Servo quay) tốn thời gian và không an toàn khi chạy trong ngữ cảnh ngắt. ISR chỉ nên ghi nhận cờ sự kiện nhanh chóng rồi nhường việc điều khiển phần cứng cho loop() để đảm bảo hệ thống ổn định.

## 10. Kết luận

- Interrupt nên dùng cho các tác vụ nhanh và chỉ thực hiện khi có thông báo
- Polling rất quan trọng cho những tác vụ cần theo dõi liên tục

## 11. Hướng phát triển
- Đếm số lần nhấn nút.
- Điều khiển Servo bằng Interrupt.
- Điều khiển thiết bị IoT bằng sự kiện.
- Kết hợp Interrupt với MQTT và Node-RED.

## 12. Minh chứng
![Simulation](images/simulation.mp4)
