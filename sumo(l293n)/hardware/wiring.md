# L293 / L293D wiring

This pin map is for a bare 16-pin L293D/L293-compatible IC. If you have a
breakout module or motor shield, follow its printed terminal labels and
schematic; do not assume its connector layout matches the IC pin numbers.

## Arduino-to-driver control connections

| Arduino Uno | L293D signal | IC pin | Purpose |
|---|---|---:|---|
| D3 (PWM) | EN1,2 | 1 | Left motor enable/speed |
| D4 | IN1 | 2 | Left motor direction |
| D5 | IN2 | 7 | Left motor direction |
| D11 (PWM) | EN3,4 | 9 | Right motor enable/speed |
| D9 | IN3 | 10 | Right motor direction |
| D10 | IN4 | 15 | Right motor direction |

## Motor outputs

| Motor | L293D output pins |
|---|---|
| Left motor | OUT1 pin 3 and OUT2 pin 6 |
| Right motor | OUT3 pin 11 and OUT4 pin 14 |

## Power and ground pins

| L293D IC pin | Connect to |
|---:|---|
| 16 (VCC1) | Regulated logic supply, normally +5 V for a 5 V Arduino setup |
| 8 (VCC2) | Motor supply within the exact IC/module rating |
| 4, 5, 12, 13 | GND |

Connect Arduino GND, driver GND, and the motor-supply negative together as
the common reference. Do not connect the motor supply to the Arduino 5V pin.
Add the supply decoupling recommended by the datasheet and module
documentation.

## Shared sensors and controls

| Device | Arduino connection |
|---|---|
| Left ultrasonic TRIG / ECHO | A1 / A0 |
| Front ultrasonic TRIG / ECHO | A3 / A2 |
| Right ultrasonic TRIG / ECHO | A5 / A4 |
| Push button | D2 to GND (INPUT_PULLUP) |
| LED/buzzer signal | D13 through a suitable current-limited/driver circuit |

## Critical current check

L293D is typically rated for about 600 mA continuous per output channel
(check the exact manufacturer datasheet and thermal conditions). Measure or
obtain each motor's stall current at the intended voltage and compare it with
the driver's limits. If the motor exceeds the rating, do not use this driver
for that motor. The L293 (without D) and L293D differ; verify the exact part
number and protection-diode arrangement. This wiring guide does not establish
that the motors are electrically compatible.

## Firmware stop behavior

The L293 firmware sets the enable PWM to zero for a stop command, which
disables the bridge outputs (coast). The existing algorithm and sensor/button
behavior are otherwise retained.
