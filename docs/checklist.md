# Stage 1 checklist

Do one session at a time. Save the code and take a photo each time one passes.

- [ ] **1. Board.** Upload with nothing wired. It prints "Motion sensor not found".
- [ ] **2. Motion sensor.** Wire 4 pins. It prints "Ready".
- [ ] **3. Button.** Hold it and flick. It prints the right gesture name.
- [ ] **4. IR receiver.** Confirm its pins, wire it, teach volume up. `P` shows address 0x7, command 0x7.
- [ ] **5. IR emitter.** Wire it with the 100 ohm resistor. The TV volume changes.
- [ ] **6. Reliability.** Do each gesture 10 times. At least 9 work.

## Explain in my own words

- [ ] How code gets onto the ESP32
- [ ] What I2C is, and what a gyroscope measures
- [ ] What a pull-up resistor does
- [ ] How a remote sends a code as light pulses
- [ ] Why an LED needs a resistor
- [ ] How the flick threshold affects missed and false gestures

## Gesture test results

| Gesture | Action | Worked out of 10 |
|---|---|---|
| Twist right | Volume up | |
| Twist left | Volume down | |
| Flick down | Mute | |
| Flick up | Power | |
