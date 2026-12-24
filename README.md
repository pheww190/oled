# OLED — ESP32 + 0.96" 128×64 display

Everything for driving a 4-pin I2C OLED from an ESP32: a test sketch, a bus scanner, a web drawing pad with video, and a small animation. All sketches are self-contained `.ino` files for the Arduino IDE.

## Wiring

| OLED | ESP32 |
|---|---|
| GND | GND |
| VDD | **3V3** — 3.3 V, never VIN |
| SCK | **D26** (GPIO 26) — SCK on these modules *is* the I2C clock |
| SDA | **D25** (GPIO 25) |

Two things that cost hours if missed:

- **The 4-pin header must be soldered.** These modules ship with the pins loose in the bag. Pushed in, they look connected and aren't — the bus then answers nothing, or answers junk addresses like `0x38,0x3a`.
- **Pass the pins to the U8g2 constructor**, not just to `Wire.begin()`. `U8G2_..._HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, SCL_PIN, SDA_PIN)` — without the last two arguments `begin()` re-initialises `Wire` on the default 21/22 and the display goes dark.

Any two free GPIOs work. Safe: 4, 5, 13, 14, 16, 17, 18, 19, 23, 25, 26, 27, 32, 33. Never 6–11 (flash) or 34–39 (input only). Avoid 0, 2, 12, 15 (boot strapping) and 1, 3 (serial).

## Requirements

- Arduino IDE with the **esp32** board package (Boards Manager)
- Library **U8g2** by oliver (Library Manager) — the only one needed
- Board: **ESP32 Dev Module**, upload 921600, flash 4MB

## The sketches

| File | What it does |
|---|---|
| `firmware/OLED_Test_Screen.ino` | **Start here.** Scans the bus, prints the address, then cycles four screens (text, filled, inverted, moving bar). |
| `firmware/OLED_Scan.ino` | Scans every two seconds, in both wire orders, and prints a verdict. Use it when the panel is dark. |
| `firmware/OLED_Web.ino` | Wi-Fi access point `OLED-Sync` / `draw1234`. Open `192.168.4.1`: draw with a finger, type text, or stream the camera or a video file at 12 fps. |
| `firmware/OLED_Draw.ino` | Same endpoints as above but no page — for the Android app in `android/`. |
| `firmware/Cat_Play.ino` | A cat batting a ball, drawn with U8g2 primitives, ~20 fps. No Wi-Fi. |
| `firmware/Serial_Check.ino` | No display at all: prints `tick 1, tick 2…` every second, to prove the board and the USB link are alive. |
| `firmware/Buzzer_Test.ino` | Passive buzzer on **D25**: scale, sweep 300–2000 Hz, beeps, Morse SOS. VCC→3V3, GND→GND, I/O→D25. |
| `firmware/Buzzer_Min.ino` | The same buzzer in 12 lines — one 1 kHz tone, on and off. |
| `firmware/HC_SR04_Test.ino` | HC-SR04 ultrasonic sensor on TRIG **D5** / ECHO **D18**: prints distance in cm every 500 ms. |

## Web pad (`OLED_Web.ino`)

| Request | Effect |
|---|---|
| `POST /frame` | form field `d=` = 1024-byte framebuffer as base64url (1366 chars), 1 bit per pixel, 8 px per byte, LSB = leftmost, rows top to bottom |
| `GET /text?m=hello` | typed text in the on-board font |
| `GET /clear` | blank |
| `GET /diag` | `{"i2c":"0x3c","found":true,"addr":"0x3c","driver":"ssd1306","frames":N}` |
| `GET /driver?set=sh1106` | switch controller if the image is shifted 2 px |
| `GET /addr?set=0x3D` | force the other address |

The page is a 5 KB string in flash, served only on request. No polling, no assets, Wi-Fi modem sleep left on — a page sitting in flash costs nothing, which is why it does not heat the board.

## Troubleshooting

| Symptom | Cause |
|---|---|
| `/diag` shows `"i2c":"none"` | No contact: header unsoldered, wrong holes, or no 3.3 V at the module. |
| Junk addresses like `0x38,0x3a` | Crossed SCK/SDA, or a joint that only half touches. |
| Found, splash drawn, then blank when Wi-Fi starts | Power: Wi-Fi bursts brown out a weak USB port. Different port or powered hub. |
| Image shifted two pixels or wrapped | SH1106 controller, not SSD1306. Set `USE_SH1106 1`, or `/driver?set=sh1106`. |
| Sketch too large to paste | Copy from a file, not the chat. Or use the raw URL: `.../raw/main/firmware/<name>.ino`. |

## Android app

`android/OLEDSync.apk` — draw on the phone, send to the panel. Signed with a throwaway key; uninstall any previous build before installing a new one, since the key changes between builds.

## Licence

Personal project, no licence file — treat the code as all rights reserved unless a licence is added.
