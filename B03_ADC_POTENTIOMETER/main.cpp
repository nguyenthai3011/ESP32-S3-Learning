
#define ADC_PIN 1
#define LED_PIN 4

#define ADC_MAX 4095
#define PWM_MAX 255

unsigned long previousMillis = 0;
const unsigned long SAMPLE_INTERVAL = 100;

void setup() {

    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);

    analogReadResolution(12);

    Serial.println("ESP32-S3 ADC STARTED");

}

void loop() {

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= SAMPLE_INTERVAL) {

        previousMillis = currentMillis;

        // 1. Read ADC multiple times
        unsigned long adcSum = 0;
        unsigned long voltageSum = 0;

        const int samples = 10;

        for (int i = 0; i < samples; i++) {

            adcSum += analogRead(ADC_PIN);

            voltageSum += analogReadMilliVolts(ADC_PIN);

        }

        // 2. Calculate average
        int adcValue = adcSum / samples;

        int voltage = voltageSum / samples;

        // 3. Convert ADC to PWM
        int pwmValue = map(adcValue, 0, ADC_MAX, 0, PWM_MAX);

        // 4. Control LED brightness
        analogWrite(LED_PIN, pwmValue);

        // 5. Display data
        Serial.print("ADC: ");
        Serial.print(adcValue);

        Serial.print(" | Voltage: ");
        Serial.print(voltage);
        Serial.print(" mV");

        Serial.print(" | PWM: ");
        Serial.println(pwmValue);

    }

}
