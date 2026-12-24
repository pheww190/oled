/*
 *  Buzzer_Test.ino  —  ESP32 + passive buzzer module.
 *
 *  WIRING  (3-pin module: VCC, GND, I/O or SIG)
 *      VCC  ->  ESP32 3V3          (VIN / 5 V is louder, still fine)
 *      GND  ->  ESP32 GND
 *      I/O  ->  ESP32 D25          (GPIO 25 — any safe GPIO works)
 *
 *  A PASSIVE buzzer has no oscillator inside: it needs a square wave, so the
 *  sketch uses tone(pin, Hz). A plain digitalWrite(HIGH) only clicks once.
 *
 *  LIBRARY  none — tone() ships with the ESP32 core.
 *  BOARD    ESP32 Dev Module, upload 921600.
 *
 *  WHAT IT DOES   plays a 7-note scale, a frequency sweep, two beeps, then
 *                 Morse SOS, and repeats. The serial monitor (115200) names
 *                 each stage, so you know which part you should be hearing.
 *
 *  NO SOUND?  Check the three wires, and that the module's signal pin is on
 *  D25. If your module is labelled ACTIVE instead of passive, it beeps on
 *  plain DC: replace tone(pin, hz) with digitalWrite(pin, HIGH) and the
 *  delays with delay(ms), then digitalWrite(pin, LOW).
 */
#include <Arduino.h>

const int BUZZER_PIN = 25;          // I/O pin of the module

void note(int hz, int ms) {
  tone(BUZZER_PIN, hz);
  delay(ms);
  noTone(BUZZER_PIN);
  delay(60);
}

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.println("\n--- buzzer test ---");
}

void loop() {
  Serial.println("scale  C5 D5 E5 F5 G5 A5 B5");
  int scale[] = { 523, 587, 659, 698, 784, 880, 988 };
  for (int i = 0; i < 7; i++) note(scale[i], 250);

  Serial.println("sweep 300 -> 2000 Hz");
  for (int f = 300; f <= 2000; f += 50) {
    tone(BUZZER_PIN, f);
    delay(20);
  }
  noTone(BUZZER_PIN);
  delay(100);

  Serial.println("beep beep");
  note(1000, 150);
  note(1000, 150);

  Serial.println("SOS  ... --- ...");
  for (int i = 0; i < 3; i++) note(900, 120);   // S
  for (int i = 0; i < 3; i++) note(900, 400);   // O
  for (int i = 0; i < 3; i++) note(900, 120);   // S

  Serial.println("silence 3 s");
  delay(3000);
}
