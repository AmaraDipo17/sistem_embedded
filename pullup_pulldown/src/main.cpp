/**
 * @file main.cpp
 * @brief Program 04: Button Debounce State Machine - STM32
 */

#include <Arduino.h>

// ==================== KONFIGURASI ====================
#define BUTTON_PIN      PB0     // External button (connected to VCC)
#define LED_PIN1        PB1     // External LED 1 (active HIGH)
#define LED_PIN2        PB4     // External LED 2 (active HIGH)
#define LED_PIN3        PB5     // External LED 3 (active HIGH)
#define DEBOUNCE_MS     50
#define BLINK_INTERVAL_MS 200

// ==================== STATE MACHINE ====================
typedef enum {
    BTN_IDLE,
    BTN_DEBOUNCE,
    BTN_PRESSED,
    BTN_RELEASED
} ButtonState_t;

// ==================== VARIABEL ====================
ButtonState_t buttonState = BTN_IDLE;
bool lastButtonRead = LOW; // pull-down idle = LOW
unsigned long debounceStartTime = 0;
unsigned long pressStartTime = 0;
uint32_t pressCount = 0;

// Blinking state (hold-to-blink)
bool blinking = false;
bool blinkLedState = false;
unsigned long lastBlinkTime = 0;

// ==================== SETUP ====================
void setup() {
    Serial.begin(115200);
    delay(2000);
    
    Serial.println("\n========================================");
    Serial.println("Program 04: Button Debounce - STM32");
    Serial.println("========================================\n");
    
    // Button is connected to VCC, enable internal pull-down
    pinMode(BUTTON_PIN, INPUT_PULLDOWN);

    // LEDs
    pinMode(LED_PIN1, OUTPUT);
    pinMode(LED_PIN2, OUTPUT);
    pinMode(LED_PIN3, OUTPUT);
    digitalWrite(LED_PIN1, LOW);
    digitalWrite(LED_PIN2, LOW);
    digitalWrite(LED_PIN3, LOW);

    Serial.printf("Button: PB0 (to VCC), LEDs: PB1, PB4, PB5 (active HIGH)\n");
    Serial.println("Press and HOLD button to BLINK LEDs; release to stop\n");
}

// ==================== LOOP ====================
void loop() {
    bool currentRead = digitalRead(BUTTON_PIN);
    
    switch (buttonState) {
        case BTN_IDLE:
            // looking for rising edge: LOW -> HIGH
            if (currentRead == HIGH && lastButtonRead == LOW) {
                buttonState = BTN_DEBOUNCE;
                debounceStartTime = millis();
            }
            break;
            
        case BTN_DEBOUNCE:
            if (millis() - debounceStartTime >= DEBOUNCE_MS) {
                // confirm still HIGH (pressed)
                if (currentRead == HIGH) {
                    buttonState = BTN_PRESSED;
                    pressStartTime = millis();

                    // start blinking while button is held
                    blinking = true;
                    blinkLedState = true;
                    lastBlinkTime = millis();
                    pressCount++;
                    digitalWrite(LED_PIN1, HIGH);
                    digitalWrite(LED_PIN2, HIGH);
                    digitalWrite(LED_PIN3, HIGH);
                    Serial.printf("Button PRESSED #%lu - BLINK START\n", pressCount);
                
                } else {
                    buttonState = BTN_IDLE;
                }
            }
            break;
            
        case BTN_PRESSED:
            // waiting for button release (HIGH -> LOW)
            if (currentRead == LOW) {
                buttonState = BTN_RELEASED;
                debounceStartTime = millis();
            }
            break;
            
        case BTN_RELEASED:
            if (millis() - debounceStartTime >= DEBOUNCE_MS) {
                // confirm still LOW (released)
                if (currentRead == LOW) {
                    unsigned long duration = millis() - pressStartTime;
                    Serial.printf("Button RELEASED - Duration: %lu ms\n\n", duration);
                    // stop blinking and turn off all LEDs
                    blinking = false;
                    digitalWrite(LED_PIN1, LOW);
                    digitalWrite(LED_PIN2, LOW);
                    digitalWrite(LED_PIN3, LOW);
                    Serial.printf("BLINK STOP\n");
                    buttonState = BTN_IDLE;
                } else {
                    buttonState = BTN_PRESSED;
                }
            }
            break;
    }
    
    lastButtonRead = currentRead;

    // Blinking update (non-blocking)
    if (blinking) {
        if (millis() - lastBlinkTime >= BLINK_INTERVAL_MS) {
            lastBlinkTime = millis();
            blinkLedState = !blinkLedState;
            digitalWrite(LED_PIN1, blinkLedState ? HIGH : LOW);
            digitalWrite(LED_PIN2, blinkLedState ? HIGH : LOW);
            digitalWrite(LED_PIN3, blinkLedState ? HIGH : LOW);
        }
    }
}

/**
 * WIRING:
 *   PB0 → Button → VCC (internal pull-down enabled)
 *   PB1 → 220R → LED1 → GND
 *   PB4 → 220R → LED2 → GND
 *   PB5 → 220R → LED3 → GND
 */