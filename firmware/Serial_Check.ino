/*
 *  Serial_Check.ino  —  is the board running, and is the serial link alive?
 *
 *  No display, no Wi-Fi, nothing else. If this prints a line every second, the
 *  board and the USB serial link are fine and the silence was timing.
 *
 *  Open Tools > Serial Monitor, set 115200, then tap EN.
 *  Expected:
 *      BOOT  reset reason: 1
 *      tick 1
 *      tick 2
 *      ...
 */
void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.print("BOOT  reset reason: ");
  Serial.println((int)esp_reset_reason());
}

void loop() {
  static uint32_t n = 0;
  Serial.print("tick ");
  Serial.println(++n);
  delay(1000);
}
