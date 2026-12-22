# LED Matrix Clock

![LED matrix desk clock showing 14:27](images/render-1-hero.jpg)

Code for a small desk clock: an ESP32-S3 SuperMini and a 32x8 MAX7219 LED matrix. It gets the time over Wi-Fi and has a small web page to manage it. The 3D-printed case is on MakerWorld: [aLED Matrix Desk Case](https://makerworld.com/en/models/3884718-aled-matrix-desk-case).

## What it does

- Shows the time, set automatically over the internet
- Wi-Fi setup from your phone, with no password in the code
- Web page at `http://ticker.local` with a live preview, brightness, display on or off, and Change Wi-Fi

## The case

| | |
|---|---|
| ![Close-up of the lit face](images/render-2-closeup.jpg) | ![Front view on a light background](images/render-3-studio.jpg) |
| ![Back view with the USB-C opening](images/render-4-back.jpg) | ![Exploded view of the case, LED matrix and ESP32](images/render-5-exploded.jpg) |

Print files and photos of the real clock: [aLED Matrix Desk Case on MakerWorld](https://makerworld.com/en/models/3884718-aled-matrix-desk-case).

These are 3D renders. The LED matrix and the ESP32 in the exploded view are simplified.

## Wiring

| LED matrix (DIN side) | ESP32-S3 |
|---|---|
| VCC | 5V |
| GND | GND |
| DIN | GPIO6 |
| CLK | GPIO4 |
| CS | GPIO7 |

## Upload

1. In the Arduino IDE, install the esp32 boards package and the libraries MD_Parola, MD_MAX72XX, ArduinoJson 7 and WiFiManager (by tzapu).
2. Open `ticker_clock/ticker_clock.ino` and set your time zone in the `TZ` line. Until you do, the clock shows UTC.
3. Select **ESP32S3 Dev Module**, set **USB CDC On Boot** to **Enabled** and upload.

## First start

1. Join the Wi-Fi network **Ticker-Setup** from your phone and pick your home network (2.4 GHz only).
2. Open `http://ticker.local` to manage the clock.

The web page has no password, so anyone on your Wi-Fi can change the settings.

If the text is mirrored or garbled, change `FC16_HW` to `GENERIC_HW` in the sketch.

## License

The code in this repository is under the [MIT License](LICENSE). The [case files on MakerWorld](https://makerworld.com/en/models/3884718-aled-matrix-desk-case) have their own license.
