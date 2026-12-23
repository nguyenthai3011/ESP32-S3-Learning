
#define ADC_PIN 1
#define SERVO_PIN 4

#define PWM_FREQ 50
#define PWM_RESOLUTION 14

#define SERVO_MIN_US 500
#define SERVO_MAX_US 2400

#define ADC_MAX 4095

const unsigned long SAMPLE_INTERVAL = 50;

unsigned long previousMillis = 0;

int currentAngle = -1;

// Convert pulse width (microseconds) to LEDC duty
uint32_t pulseToDuty(int pulseUs) {

    const uint32_t maxDuty = (1UL << PWM_RESOLUTION) - 1;

    return (uint32_t)(
        (uint64_t)pulseUs * maxDuty / 20000
    );

}

// Control servo by angle
void setServoAngle(int angle) {

    angle = constrain(angle, 0, 180);

    int pulseUs = map(
        angle,
        0,
        180,
        SERVO_MIN_US,
        SERVO_MAX_US
    );

    uint32_t duty = pulseToDuty(pulseUs);

    ledcWrite(SERVO_PIN, duty);

    currentAngle = angle;
}

void setup() {

    Serial.begin(115200);

    analogReadResolution(12);

    // Configure LEDC PWM
    bool pwmReady = ledcAttach(
        SERVO_PIN,
        PWM_FREQ,
        PWM_RESOLUTION
    );

    if (!pwmReady) {

        Serial.println("PWM INIT FAILED");

        while (true) {
            delay(1000);
        }
    }

    setServoAngle(90);

    Serial.println("ESP32-S3 SERVO CONTROL STARTED");

}

void loop() {

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= SAMPLE_INTERVAL) {

        previousMillis = currentMillis;

        // Read average ADC
        unsigned long adcSum = 0;

        const int samples = 10;

        for (int i = 0; i < samples; i++) {

            adcSum += analogRead(ADC_PIN);

        }

        int adcValue = adcSum / samples;

        // Convert ADC to angle
        int angle = map(
            adcValue,
            0,
            ADC_MAX,
            0,
            180
        );

        angle = constrain(angle, 0, 180);

        // Update servo
        if (angle != currentAngle) {

            setServoAngle(angle);

        }

        // Display data
        Serial.print("ADC: ");
        Serial.print(adcValue);

        Serial.print(" | Angle: ");
        Serial.print(angle);

        Serial.println(" degrees");

    }

}
