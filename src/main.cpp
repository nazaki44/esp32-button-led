#include <Arduino.h>

#define BUTTON_PIN 0  // Кнопка подключена к GPIO0
#define LED_PIN 2     // Светодиод подключен к GPIO2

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
    Serial.println("System started. Press button to toggle LED.");
}

void loop() {
    currentButtonState = digitalRead(BUTTON_PIN);

    // Антидребезг кнопки
    if (currentButtonState != lastButtonState) {
        lastDebounceTime = millis();
    }

    if ((millis() - lastDebounceTime) > debounceDelay) {
        if (currentButtonState != ledState) {
            ledState = currentButtonState;

            if (ledState == LOW) {  // Кнопка нажата (LOW, т.к. INPUT_PULLUP)
                digitalWrite(LED_PIN, !digitalRead(LED_PIN));

                if (digitalRead(LED_PIN) == HIGH) {
                    Serial.println("LED ON");
                } else {
                    Serial.println("LED OFF");
                }
            }
        }
    }

    lastButtonState = currentButtonState;
}