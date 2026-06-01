# Simple Arduino Rube Goldberg Machine

A **Rube Goldberg machine** is a contraption that completes a simple task
through a deliberately over-complicated chain reaction. This project is a
beginner-friendly version: press one button and watch five steps fire off in
sequence.

## The chain reaction

1. **Press the start button** — kicks off the machine.
2. **LED blinks** — a visual "spark" / countdown.
3. **Servo swings an arm** — knocks a marble onto a ramp.
4. **Marble rolls past an IR sensor** — the sensor detects it.
5. **Buzzer beeps** — the grand finale, then the machine resets.

Each step is triggered by the one before it, just like a real Rube Goldberg
machine.

## Parts list

| Qty | Part                                  | Notes                                  |
|-----|---------------------------------------|----------------------------------------|
| 1   | Arduino Uno (or Nano/Mega)            | Any 5V board works                     |
| 1   | Push button                           | Momentary, the "start" trigger         |
| 1   | LED + 220Ω resistor                   | Any color                              |
| 1   | SG90 micro servo                      | The marble-knocking arm                |
| 1   | IR obstacle-avoidance sensor          | Reads LOW when something is in front   |
| 1   | Passive or active buzzer              | Active buzzer also works with `tone()` |
| —   | Breadboard + jumper wires             |                                        |
| 1   | A marble + a small ramp               | The physical part of the machine!      |

## Wiring

```
Push button:   one leg -> pin 2,   other leg -> GND   (uses internal pull-up)
LED:           pin 9 -> 220Ω resistor -> LED + (anode), LED - (cathode) -> GND
Servo:         signal -> pin 6,  VCC -> 5V,  GND -> GND
IR sensor:     OUT -> pin 4,     VCC -> 5V,  GND -> GND
Buzzer:        + -> pin 8,       - -> GND
```

> Tip: the SG90 servo can usually be powered from the Arduino's 5V pin for a
> light arm. If the servo jitters or the board resets, power the servo from a
> separate 5V supply and connect the grounds together.

## Building the physical machine

1. Mount the servo so its horn sits next to a marble resting at the top of a
   ramp.
2. When the servo swings (step 3), the horn nudges the marble loose.
3. Position the IR sensor partway down the ramp so the rolling marble passes
   in front of it (step 4).
4. The buzzer just needs to be heard — mount it anywhere.

You can swap any stage for your own idea: a relay, a small DC motor, a second
servo that drops dominoes, etc. The code is structured so each step is its own
function.

## Uploading the code

1. Open `RubeGoldberg/RubeGoldberg.ino` in the [Arduino IDE](https://www.arduino.cc/en/software).
2. The `Servo` library is built in, so there's nothing extra to install.
3. Select your board and port under **Tools**.
4. Click **Upload**.
5. Open **Tools → Serial Monitor** (9600 baud) to follow along — each step
   prints a message.
6. Press the button and enjoy the chaos.

## Tuning

All the adjustable values are constants near the top of the sketch:

- `SERVO_REST` / `SERVO_KNOCK` — the arm's up/down angles.
- `BLINK_COUNT` / `BLINK_MS` — how the LED blinks.
- `IR_TIMEOUT_MS` — how long to wait for the marble before giving up.

Happy building!
