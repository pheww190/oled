/*
 *  HC_SR04_Test.ino  —  ESP32 + HC-SR04 ultrasonic distance sensor.
 *
 *  WIRING
 *      HC-SR04 VCC   ->  ESP32 VIN  (5 V — the module wants 5 V)
 *      HC-SR04 GND   ->  ESP32 GND
 *      HC-SR04 TRIG  ->  ESP32 D5
 *      HC-SR04 ECHO  ->  ESP32 D18   through a divider (see below)
 *
 *  IMPORTANT: ECHO outputs 5 V, and ESP32 pins are 3.3 V only. Put a divider on
 *  the ECHO line:  ECHO --[1k]--+-- D18
 *                              |
 *                            [2k]
 *                              |
 *                             GND
 *  That gives 3.3 V to the pin. (Some HC-SR04 clones are 3.3 V friendly and
 *  work direct; the classic blue board is not.)
 *
 *  LIBRARY  none.  BOARD  ESP32 Dev Module, upload 921600.
 *
 *  WHAT IT DOES   fires a 10 us pulse every 500 ms, times the echo, prints the
 *                 distance in cm to the serial monitor at 115200. Also prints
 *                 "no echo" when nothing comes back (wired wrong, or out of range).
 */
#include <Arduino.h>

const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

float measureCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long us = pulseIn(ECHO_PIN, HIGH, 30000UL);   // 30 ms timeout
  if (us == 0) return -1;
  return us * 0.0343f / 2.0f;                            // speed of sound, there and back
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  Serial.println("\n--- HC-SR04 test ---");
}

void loop() {
  // median of three, to skip the odd bad reading
  float a = measureCm(); delay(20);
  float b = measureCm(); delay(20);
  float c = measureCm();
  float d = max(min(a, b), min(max(a, b), c));

  if (d < 0) {
    Serial.println("no echo  (check wiring / divider / range)");
  } else {
    Serial.print("distance: ");
    Serial.print(d, 1);
    Serial.print(" cm");
    if (d > 400) Serial.print("  (beyond the sensor's ~4 m range)");
    Serial.println();
  }
  delay(500);
}
