# Wiring, stage 1

Unplug the USB cable before changing any wire. Use 3V3, never 5V.

| Part | Pin | Goes to |
|---|---|---|
| Motion sensor | VCC | 3V3 |
| Motion sensor | GND | GND |
| Motion sensor | SDA | GPIO 21 |
| Motion sensor | SCL | GPIO 22 |
| Button | S | GPIO 25 |
| Button | middle (+) | 3V3 |
| Button | - | GND |
| IR emission | S | 100 ohm resistor, then GPIO 26 |
| IR emission | middle | not connected |
| IR emission | - | GND |
| IR receiver | G (left) | GND |
| IR receiver | R (middle) | 3V3 |
| IR receiver | Y (right) | GPIO 27 |

**Not confirmed yet:** which physical pin on the IR receiver is S, + and -. Do not power it until this is settled.

On the motion sensor, ECL and EDA are not SCL and SDA. Leave them empty.

## Expected TV codes (Samsung UN50F5500AF)

| Button | Address | Command |
|---|---|---|
| Power | 0x7 | 0x2 |
| Volume up | 0x7 | 0x7 |
| Volume down | 0x7 | 0xB |
| Mute | 0x7 | 0xF |

These are the standard Samsung codes. Compare them with what `P` prints.
