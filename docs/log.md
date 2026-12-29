# Project log

Copy this block after each session.

## YYYY-MM-DD, session name

- What I did:
- What happened:
- What is next:

## 2026-12-28, Session 1: Board

- What I did: Plugged in the ESP32 with nothing attached and uploaded magic_wand.ino.
- What happened: The Serial Monitor printed "Motion sensor not found. Check SDA, SCL and power." This is the expected result with no sensor connected.
- What is next: Session 2, wire the motion sensor.

## 2026-12-28, Session 2: Motion sensor

- What I did: Plugged the motion sensor into the breadboard. Wired SDA to D21, SCL to D22, VCC to the + rail and GND to the - rail.
- What happened: At first VCC and GND were not connected to the rails, so I added those two wires. Then the Serial Monitor printed "Ready".
- What is next: Session 3, wire the button.

## 2026-12-28, Session 3: Button

- What I did: Wired the button to D18, the + rail and the - rail. Moved the planned pins to D18 (button), D19 (IR receiver) and D23 (IR emitter), because the ESP32 covers the breadboard holes next to D25, D26 and D27.
- What happened: All 7 tests passed.

| Test | Result |
|---|---|
| Twist right | Y positive, 3 out of 3 |
| Twist left | Y negative, 3 out of 3 |
| Flick up | X positive, 3 out of 3 |
| Flick down | X negative, 3 out of 3 |
| Fast movement, no button | Nothing printed |
| Slow movement, button held | Nothing printed |
| Back and forth in one press | One name, Y positive |

- Note: Flick down did not work at first. It printed nothing or X positive, because lifting the wand first counts as a flick up. Tilting up before pressing the button fixed it, and later it also worked without tilting.
- What is next: Session 4, wire the IR receiver and check G, R and Y before powering it.
