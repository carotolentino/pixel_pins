# PixelPins

**Small device. Big ideas.**

PixelPins is a DIY electronic keychain kit designed to spark interest in STEM among high school students through electronics, programming and pixel-art creativity. This repository contains the firmware for the Phase 01 prototype: an animated scene of a bunny hopping across a field while the sky cycles from day to night.

Developed for the Project Management course at CETYS Universidad by Fernanda Contreras, Carolina Tolentino and Dinora Rodriguez.

## What the animation does

- **Day and night cycle (20 seconds):** the sky, grass and clouds blend smoothly between day and night colors.
  - 0 to 7 s: day
  - 7 to 10 s: sunset
  - 10 to 17 s: night
  - 17 to 20 s: sunrise
- **Sun and moon:** the sun sets as night falls and a crescent moon rises in its place.
- **Twinkling stars:** eight stars fade in after sunset and sparkle at different times.
- **Hopping bunny:** the bunny jumps once per second following a sine curve, and its shadow shrinks while it is in the air.
- **Moving grass:** the grass scrolls continuously to give the feeling of motion.

## Hardware

- **Seeed Studio XIAO ESP32-S3:** main microcontroller
- **1.54" IPS display (ST7789, 240 x 240):** SPI display
- **LiPo battery:** portable power
- **Switch, wires and connectors:** direct wiring, no custom PCB
- **USB-C data cable:** programming and charging

### Wiring

```
Display pin              XIAO ESP32-S3
-----------              -------------
1  GND               --->  GND
2  VCC  (3.3 V)      --->  3V3
3  SCL  (SPI clock)  --->  D8
4  SDA  (SPI data)   --->  D10
5  RES  (reset)      --->  D1
6  DC   (data/cmd)   --->  D2
7  CS   (enable)     --->  D3
8  BLK  (backlight)  --->  D0
```

The display does not send data back, so MISO is not used.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Add the ESP32 boards package: go to **File > Preferences** and paste this URL in *Additional boards manager URLs*:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
   Then install **esp32 by Espressif Systems** from **Tools > Board > Boards Manager**.
3. Install these libraries from **Tools > Manage Libraries**:
   - Adafruit GFX Library
   - Adafruit ST7735 and ST7789 Library
4. Select **Tools > Board > XIAO_ESP32S3** and the correct port.
5. Open the sketch and click **Upload**.

## How the code works

- **`GFXcanvas16 cuadro`:** an off-screen frame buffer (240 x 135 pixels). Each frame is drawn here first and then sent to the display at once, which prevents flickering.
- **`mezclar()`:** blends two RGB colors by an amount from 0 to 1 and returns a 16-bit RGB565 color. Used for every day/night transition.
- **`dibujarConejo()`:** draws the bunny from simple shapes (circles, rounded rectangles and a triangle).
- **`dibujarNube()`:** draws a cloud from three overlapping circles.
- **`setup()`:** starts SPI, initializes the display in landscape mode and turns on the backlight.
- **`loop()`:** uses `millis()` to calculate where we are in the 20-second cycle, draws the whole scene to the buffer and pushes it to the screen.

The variable `noche` goes from 0 (full day) to 1 (full night) and controls every color in the scene, so changing one value changes the whole mood of the animation.

## Make it yours

PixelPins is meant to be customized. Some easy places to start:

- **Colors:** change the RGB values passed to `mezclar()` for the sky, grass or clouds.
- **Cycle length:** change `20000UL` in `loop()` to make the day longer or shorter.
- **Jump height and speed:** change `32` in `sinf(fase * PI)` for a higher jump, or `1000UL` for a faster or slower hop.
- **Character:** edit `dibujarConejo()` or write your own drawing function with shapes from the [Adafruit GFX library](https://learn.adafruit.com/adafruit-gfx-graphics-library).
- **Stars:** add or move positions in the `posiciones` array (remember to update the loop count).

## Project status

Phase 01: functional prototype and workshop. Mass production and a custom PCB are out of scope for this phase.
