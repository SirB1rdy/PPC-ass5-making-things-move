# PPC assignment 5, **Making Things Move**

The task is to build a light tracker/scanner. An RC servo carries two LDRs and turns toward the brightest light source in the room, or away from the shadow of, for example, your hand.

## Setup

![Full setup:](docs/monster1.jpg)

![The Monster can "Will add unwanted noise to your signal but you do you"](docs/monster2.jpg)

### Hardware

- Arduino Uno (powered over USB)
- SG90 micro servo, with the small servo breadboard mounted on top
- 2x LDR (light-dependent resistor), on the servo's breadboard so they turn with it
- Breadboard, jumper wires and alligator clips
- 1x Monster Energy can, empty, used in the wiring

### Wiring

Both LDRs sit in the same voltage divider: one runs from 5V to A0 and the other from A0 to GND. The voltage on A0 therefore depends on the ratio of light between the two sensors:

- Equal light on both LDRs --> about 2.5 V (about 512)
- More light on one side --> the voltage moves toward 5V or toward GND

This means one analog pin is enough to tell which side is brighter. It answers the chapter's question *"What happens if you use both of the sensors in the same voltage divider?"*

## Code: [`ArduinoPWM.ino`](ArduinoPWM.ino)

```cpp
target = map(analogRead(A0), 0, 1023, 0, 180);   // light ratio -> servo angle
current = s.read();
current += max(-1, min(1, target - current));    // move at most 1° per step
s.write(current);
delay(10);
```

1. The program reads the divider on **A0** (0–1023).
2. `map()` converts that reading to a target angle of 0–180°.
3. The servo does not jump straight to the target. Each loop it moves **at most 1°** toward it, with a 10 ms delay between steps. This smooths out noisy LDR readings and stops the servo from snapping around. It also limits the current peaks that can reset the Arduino when the servo is powered from the board.

The servo uses the built-in `Servo` library on pin 9. This library generates the 50 Hz pulse signal (1–2 ms pulse width) that an RC servo expects.

## Concepts used

- `analogRead()` and the voltage divider (resistive sensors)
- `map()` for rescaling ranges
- PWM and RC servo control (`Servo.h`)
- Smoothing the actuator output