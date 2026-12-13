#include <Arduino.h>

// Pin map (ESP32-S3-DevKitC-1)
const int LED_PIN = 4;
const int BUTTON_PIN = 5;
const int LDR_PIN = 6;
const int PIR_PIN = 7;

const unsigned long DEBOUNCE_MS = 50;
const unsigned long LDR_PRINT_INTERVAL_MS = 1000;

bool armed = false;
int stableButton = HIGH;
int lastButtonReading = HIGH;
unsigned long lastButtonChange = 0;
unsigned long lastLdrPrint = 0;
int lastPirState = LOW;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // button is active-low
  // pulldown so a disconnected PIR wire reads LOW instead of floating
  // (floating input caused false motion events during testing)
  pinMode(PIR_PIN, INPUT_PULLDOWN);
}

void loop() {
  // button: non-blocking debounce, toggles armed state (REQ-006)
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastButtonReading) {
    lastButtonChange = millis();
  }
  if (millis() - lastButtonChange > DEBOUNCE_MS && reading != stableButton) {
    stableButton = reading;
    if (stableButton == LOW) {
      armed = !armed;
      digitalWrite(LED_PIN, armed);
      Serial.println(armed ? "[BTN] armed" : "[BTN] disarmed");
    }
  }
  lastButtonReading = reading;

  // PIR: log only on state change
  int pirState = digitalRead(PIR_PIN);
  if (pirState != lastPirState) {
    Serial.println(pirState == HIGH ? "[PIR] motion" : "[PIR] idle");
    lastPirState = pirState;
  }

  // LDR: raw ADC value (0-4095), once per second
  if (millis() - lastLdrPrint > LDR_PRINT_INTERVAL_MS) {
    lastLdrPrint = millis();
    Serial.print("[LDR] ");
    Serial.println(analogRead(LDR_PIN));
  }
}