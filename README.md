# Robo Sumo

Autonomous Robo Sumo project with two Arduino firmware variants. Both variants use the same three-ultrasonic-sensor arrangement, start/settings button, signal output, and opponent-search logic.

## Firmware variants

| Folder | Motor driver | Sketch |
|---|---|---|
| `sumo(l293n)/` | L293 / L293D | `firmware/RoboSumo_L293.ino` |
| `sumo(xy160d)/` | XY-160D | `firmware/RoboSumo_XY160D.ino` |

Use only the firmware and wiring guide for the driver installed on the robot.

## Arduino Uno pin map

| Function | Pin |
|---|---|
| Left motor enable / PWM | D3 |
| Left motor direction | D4, D5 |
| Right motor enable / PWM | D11 |
| Right motor direction | D9, D10 |
| Left ultrasonic TRIG / ECHO | A1 / A0 |
| Front ultrasonic TRIG / ECHO | A3 / A2 |
| Right ultrasonic TRIG / ECHO | A5 / A4 |
| Start/settings button | D2 to GND |
| LED / buzzer signal | D13 (use suitable current limiting or driver circuitry) |

## Repository contents

- `sumo(l293n)/` — L293-family firmware and wiring documentation
- `sumo(xy160d)/` — XY-160D firmware and wiring documentation
- `docs/` — shared firmware notes
- `LICENSE` — MIT License

## Important electrical checks

L293D is typically rated around 600 mA continuous per channel, subject to the exact part, supply, and thermal conditions. Check the motor stall current before using it; do not use the L293D if the motor current exceeds the driver's rating. Confirm the exact chip or module pinout from its datasheet before wiring.

The original firmware does not establish battery, regulator, or motor-supply wiring. Do not infer these connections from the pin map.

## Documentation

- [Settings manual (Uzbek)](docs/SETTINGS-MANUAL-UZ.md)
- [Shared firmware notes](docs/SHARED-FIRMWARE-NOTES.md)

## Build

Open the `.ino` file in the matching variant folder with Arduino IDE. Select the correct board and port. The sketches use Arduino's built-in `EEPROM` library.

## Status

Firmware and wiring documentation are uploaded. Mechanical assets can be added in a separate commit.
