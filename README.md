# Magic Wand Remote

A wand that controls a TV with wrist flicks. Hold the button, move the wand, and it sends the infrared code it learned for that movement.

**Status:** stage 1, breadboard version. Not yet tested on hardware.

## How it works

1. A motion sensor measures how fast the wand is turning.
2. The code decides which of six movements it was.
3. An infrared LED sends the matching code to the TV.

## Parts for stage 1

- ESP32 dev board (ESP-WROOM-32, USB-C)
- Motion sensor board (MPU-9250/6500/9255)
- IR receiver, IR emission and button modules (ELEGOO 37 sensor kit)
- 100 ohm resistor, breadboard, jumper wires

Wiring is in [docs/wiring.md](docs/wiring.md).

## Run it

1. In the Arduino IDE, install the **esp32** boards package by Espressif Systems and the **IRremote** library, version 4.7.1.
2. Open `magic_wand/magic_wand.ino` and select **ESP32 Dev Module**.
3. Upload, then open the Serial Monitor at 115200 baud.

| Command | What it does |
|---|---|
| `L` | Learn a gesture from a real remote |
| `P` | Print the saved codes |
| `C` | Clear all saved codes |

## Stages

- [ ] 1. Breadboard: gestures control the TV
- [ ] 2. Bluetooth: control the Fire Stick
- [ ] 3. Room range: stronger infrared LEDs
- [ ] 4. Real wand: PCB, battery, 3D printed case
- [ ] 5. Pointing: the wand knows which device it is aimed at

## Folders

| Path | Contents |
|---|---|
| `magic_wand/` | Arduino code |
| `docs/` | Wiring, checklist, log and ideas for later |
| `photos/` | Wiring photos and demos |
