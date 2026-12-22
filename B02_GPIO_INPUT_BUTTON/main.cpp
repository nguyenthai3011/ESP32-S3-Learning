
const int LED_PIN = 4;
const int BUTTON_PIN = 5;

const unsigned long DEBOUNCE_TIME = 50;

bool ledState = false;

int buttonState = HIGH;
int lastButtonReading = HIGH;

unsigned long lastDebounceTime = 0;

void setup() {

    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    digitalWrite(LED_PIN, LOW);

    Serial.println("SYSTEM READY");
}

void loop() {

    int reading = digitalRead(BUTTON_PIN);

    // Phat hien khi tin hieu thay doi
    if (reading != lastButtonReading) {

        lastDebounceTime = millis();
    }

    // Xac nhan tin hieu da on dinh 50ms
    if (millis() - lastDebounceTime >= DEBOUNCE_TIME) {

        if (reading != buttonState) {

            buttonState = reading;

            // Chi xu ly khi nut duoc nhan
            if (buttonState == LOW) {

                ledState = !ledState;

                digitalWrite(LED_PIN, ledState);

                if (ledState) {

                    Serial.println("LED ON");

                } else {

                    Serial.println("LED OFF");
                }
            }
        }
    }

    lastButtonReading = reading;
}
