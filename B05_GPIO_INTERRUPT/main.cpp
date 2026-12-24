#define BUTTON_PIN 5
#define LED_PIN 6

// Flag duoc chia se giua ISR va loop
volatile bool buttonInterruptFlag = false;

bool ledState = false;
bool debouncePending = false;

unsigned long debounceStart = 0;
const unsigned long DEBOUNCE_TIME = 30;

// [MỚI] Biến đếm số lần nhấn nút hợp lệ
unsigned long pressCount = 0;

// ========================================
// INTERRUPT SERVICE ROUTINE
// ========================================
void ARDUINO_ISR_ATTR buttonISR() {
    // Chi ghi nhan su kien
    buttonInterruptFlag = true;
}

// ========================================
// SETUP
// ========================================
void setup() {
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    attachInterrupt(
        digitalPinToInterrupt(BUTTON_PIN),
        buttonISR,
        FALLING
    );

    Serial.println("ESP32-S3 INTERRUPT STARTED");
    Serial.println("Press the button!");
    Serial.println(); // Dòng trống cho giống mẫu hiển thị
}

// ========================================
// LOOP
// ========================================
void loop() {
    // Lay su kien tu ISR mot cach an toan
    bool newEvent = false;

    noInterrupts();
    if (buttonInterruptFlag) {
        buttonInterruptFlag = false;
        newEvent = true;
    }
    interrupts();

    // Phat hien su kien moi
    if (newEvent) {
        debouncePending = true;
        debounceStart = millis();
    }

    // Xu ly debounce khong chan
    if (debouncePending && millis() - debounceStart >= DEBOUNCE_TIME) {
        debouncePending = false;

        // Xac nhan nut van dang duoc nhan
        if (digitalRead(BUTTON_PIN) == LOW) {
            ledState = !ledState;
            digitalWrite(LED_PIN, ledState ? HIGH : LOW);

            // [MỚI] Tăng biến đếm sau khi đã xác nhận nhấn hợp lệ
            pressCount++;

            Serial.print("LED STATE: ");
            Serial.println(ledState ? "ON" : "OFF");

            // [MỚI] In số lần nhấn ra Serial Monitor
            Serial.print("PRESS COUNT: ");
            Serial.println(pressCount);
            Serial.println(); // Xuống dòng để dễ đọc
        }
    }
}