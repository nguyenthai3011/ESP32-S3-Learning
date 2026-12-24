
#define BUTTON_PIN 5
#define LED_PIN 6

// Flag duoc chia se giua ISR va loop
volatile bool buttonInterruptFlag = false;

bool ledState = false;
bool debouncePending = false;

unsigned long debounceStart = 0;

const unsigned long DEBOUNCE_TIME = 30;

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
    if (
        debouncePending &&
        millis() - debounceStart >= DEBOUNCE_TIME
    ) {

        debouncePending = false;

        // Xac nhan nut van dang duoc nhan
        if (digitalRead(BUTTON_PIN) == LOW) {

            ledState = !ledState;

            digitalWrite(
                LED_PIN,
                ledState ? HIGH : LOW
            );

            Serial.print("LED STATE: ");

            Serial.println(
                ledState ? "ON" : "OFF"
            );

        }

    }

}
