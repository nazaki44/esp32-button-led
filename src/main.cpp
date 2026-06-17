#include <Arduino.h>

#define BUTTON_PIN 0  // Кнопка на GPIO0
#define LED_PIN 2     // Светодиод на GPIO2

bool ledState = false;
bool lastButtonState = HIGH;
bool currentButtonState;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

void setup() {
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW);
    Serial.println("System started");
}

void loop() {
    currentButtonState = digitalRead(BUTTON_PIN);

    // Антидребезг
    if (currentButtonState != lastButtonState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        // Детектирование нажатия (переход от HIGH к LOW)
        if (currentButtonState == LOW && lastButtonState == HIGH) {
            ledState = !ledState;

            if (ledState) {
                digitalWrite(LED_PIN, HIGH);
                Serial.println("LED ON");
            } else {
                digitalWrite(LED_PIN, LOW);
                Serial.println("LED OFF");
            }
        }
    }

    lastButtonState = currentButtonState;
    delay(10);
}