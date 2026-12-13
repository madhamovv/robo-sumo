# XY-160D wiring

The following signal assignments are taken from the XY-160D firmware. Check
the labels on the actual driver board before connecting anything; board
terminal layouts can vary.

## Arduino-to-driver connections

| Arduino Uno | XY-160D terminal | Purpose |
|---|---|---|
| D3 (PWM) | ENA | Left motor speed |
| D4 | IN1 | Left motor direction |
| D5 | IN2 | Left motor direction |
| D11 (PWM) | ENB | Right motor speed |
| D9 | IN3 | Right motor direction |
| D10 | IN4 | Right motor direction |

## Shared sensors and controls

| Device | Arduino connection |
|---|---|
| Left ultrasonic TRIG / ECHO | A1 / A0 |
| Front ultrasonic TRIG / ECHO | A3 / A2 |
| Right ultrasonic TRIG / ECHO | A5 / A4 |
| Push button | D2 to GND (INPUT_PULLUP) |
| LED/buzzer signal | D13 through a suitable current-limited/driver circuit |

## Power and commissioning notes

Use the motor driver's documented motor-supply input and logic-supply
requirements. Join Arduino GND and driver GND as a common reference. Do not
infer supply voltage or battery wiring from this pin map: the original source
code does not specify the battery or regulator connections.

Before a full test, raise the robot so its wheels cannot touch the floor,
verify forward/reverse directions, and confirm that the driver, motors, and
power supply are within their rated current and voltage limits.
