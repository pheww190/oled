/*
 *  OLED_Test_Screen.ino  —  the only test you need to prove the display works.
 *
 *  WIRING  (4-pin I2C module) — any two free GPIOs work, see the table below
 *      OLED GND  ->  ESP32 GND
 *      OLED VDD  ->  ESP32 3V3      (3.3 V, never VIN)
 *      OLED SCK  ->  ESP32 D26      (SCK on these modules is the I2C clock)
 *      OLED SDA  ->  ESP32 D25
 *
 *  TO USE DIFFERENT PINS: change SDA_PIN and SCL_PIN below, and the same two
 *  numbers in the u8g2 constructor further down. Both places must match.
 *
 *      safe:     4, 5, 13, 14, 16, 17, 18, 19, 23, 25, 26, 27, 32, 33
 *      avoid:    6-11 (flash), 34-39 (input only, no output)
 *      avoid:    0, 2, 12, 15 (boot strapping; 2 is the onboard LED)
 *      avoid:    1, 3 (UART0 — the serial monitor)
 *
 *  The four pins on the module must be SOLDERED. Pushed-in wires give no contact.
 *
 *  LIBRARY  Arduino IDE > Library Manager > "U8g2" by oliver
 *  BOARD    ESP32 Dev Module, upload 921600
 *
 *  WHAT IT DOES
 *      prints the I2C scan to the serial monitor at 115200, then cycles four
 *      screens so you can see the panel respond: text, filled box, inverted,
 *      moving bar. If the picture is shifted 2 px, set USE_SH1106 to 1.
 */
#include <Wire.h>
#include <U8g2lib.h>

#define USE_SH1106 0                       // 1 = shifted image, cheap modules
#define SDA_PIN 25                         // <- data
#define SCL_PIN 26                         // <- clock

/* rotation, reset, clock, data — the pins must match SDA_PIN / SCL_PIN above */
U8G2_SSD1306_128X64_NONAME_F_HW_I2C ssd(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);
U8G2_SH1106_128X64_NONAME_F_HW_I2C  sh (U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN);
U8G2 *d = nullptr;
int stage = 0;

void setup() {
  Serial.begin(115200);
  delay(400);
  Serial.println("\n--- OLED test ---");

  Wire.begin(SDA_PIN, SCL_PIN);
  delay(30);

  Serial.print("I2C scan:");
  int found = 0;
  bool oled = false;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.print(" 0x");
      if (a < 16) Serial.print("0");
      Serial.print(a, HEX);
      found++;
      if (a == 0x3C || a == 0x3D) oled = true;
    }
  }
  if (!found) Serial.print(" nothing");
  Serial.println();

  if (!oled) {
    Serial.println("No OLED at 0x3C or 0x3D.");
    Serial.print("Check: soldered header, VDD on 3V3, SCK->D"); Serial.print(SCL_PIN); Serial.print(", SDA->D"); Serial.println(SDA_PIN);
    return;
  }

  d = USE_SH1106 ? (U8G2 *)&sh : (U8G2 *)&ssd;
  d->setI2CAddress(oled ? 0x3C << 1 : 0x3D << 1);
  d->begin();
  d->setPowerSave(0);
  d->setContrast(255);
  Serial.println("Display initialised. Four screens, 3 s each.");
}

void loop() {
  if (!d) { delay(1000); return; }

  d->clearBuffer();
  switch (stage) {
    case 0:                                  // text
      d->setFont(u8g2_font_7x13B_tr);
      d->drawStr(0, 14, "OLED OK");
      d->setFont(u8g2_font_6x12_tf);
      d->drawStr(0, 30, "128 x 64");
      d->drawStr(0, 44, USE_SH1106 ? "SH1106" : "SSD1306");
      char pins[12]; snprintf(pins, sizeof pins, "SDA%d/SCL%d", SDA_PIN, SCL_PIN); d->drawStr(0, 58, pins);
      break;

    case 1:                                  // filled box: every pixel on
      d->drawBox(0, 0, 128, 64);
      break;

    case 2:                                  // inverted frame
      d->drawBox(0, 0, 128, 64);
      d->setDrawColor(0);
      d->drawBox(6, 6, 116, 52);
      d->setDrawColor(1);
      d->setFont(u8g2_font_7x13B_tr);
      d->drawStr(24, 38, "INVERT");
      break;

    default: {                               // moving bar
      d->drawFrame(0, 0, 128, 64);
      static uint8_t x = 0;
      d->drawBox(x, 24, 24, 16);
      x = (x + 8) % 104;
      break;
    }
  }
  d->sendBuffer();

  Serial.print("screen ");
  Serial.println(stage + 1);
  stage = (stage + 1) % 4;
  delay(3000);
}
