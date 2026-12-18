/*
 *  OLED_Scan.ino  —  find the OLED on the bus, without any timing to miss.
 *
 *  Scans continuously, every 2 seconds, in both wire orders, and prints a
 *  verdict. Open Serial Monitor at 115200 and just watch — no reset needed,
 *  no single-shot output to lose.
 *
 *  WIRING  GND->GND   VDD->3V3   SCK/SCL->D26   SDA->D25
 *  The header must be SOLDERED to the module.
 */
#include <Wire.h>

void scan(const char *label, int sda, int scl) {
  Wire.end();
  Wire.begin(sda, scl);
  delay(30);

  int count = 0;
  bool oled = false;
  Serial.print(label);
  Serial.print("  ->  ");
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.print("0x");
      if (a < 16) Serial.print("0");
      Serial.print(a, HEX);
      Serial.print(" ");
      count++;
      if (a == 0x3C || a == 0x3D) oled = true;
    }
  }
  if (!count) Serial.print("nothing");
  Serial.println();
  if (oled) Serial.println("   VERDICT: OLED IS ANSWERING on this order");
  else if (count) Serial.println("   VERDICT: devices answer, but none is an OLED (0x3C/0x3D)");
  else Serial.println("   VERDICT: bus empty - power, solder or wires");
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\nOLED scan: repeat every 2 s\n");
}

void loop() {
  scan("SDA=25 SCL=26 (labelled order)", 25, 26);
  scan("SDA=26 SCL=25 (crossed)      ", 26, 25);
  Serial.println("---");
  delay(2000);
}
