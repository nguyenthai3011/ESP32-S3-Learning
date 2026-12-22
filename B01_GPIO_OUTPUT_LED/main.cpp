
const int LED_PIN = 4;

// Thoi gian LED sang va tat
const unsigned long ON_TIME = 200;
const unsigned long OFF_TIME = 800;

unsigned long previousMillis = 0;

bool ledState = true;

void setup() {

    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, HIGH);

    previousMillis = millis();

    Serial.println("ESP32-S3 STARTED");
    Serial.println("LED ON");
}

void loop() {

    unsigned long currentMillis = millis();

    // Neu LED dang sang thi kiem tra ON_TIME
    // Neu LED dang tat thi kiem tra OFF_TIME

    unsigned long interval;

    if (ledState == true) {
        interval = ON_TIME;
    } else {
        interval = OFF_TIME;
    }

    if (currentMillis - previousMillis >= interval) {

        previousMillis = currentMillis;

        // Dao trang thai LED
        ledState = !ledState;

        digitalWrite(LED_PIN, ledState ? HIGH : LOW);

        if (ledState == true) {
            Serial.println("LED ON");
        } else {
            Serial.println("LED OFF");
        }
    }
}
