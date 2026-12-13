# Robo Sumo — Settings Manual (Uzbek)

This manual describes the settings behavior implemented in both firmware variants:

- `sumo(l293n)/firmware/RoboSumo_L293.ino`
- `sumo(xy160d)/firmware/RoboSumo_XY160D.ino`

The button/settings logic is the same in both sketches.

## 1. What can be configured?

The button sets the robot's **start delay** from **1 to 15 seconds**.

The chosen value is saved in Arduino EEPROM, so it remains stored after power is switched off.

If EEPROM contains an invalid value (for example, after a fresh upload), the firmware uses a default delay of **5 seconds**.

## 2. Button and signal connections

| Part | Arduino Uno pin | Connection |
|---|---|---|
| Settings/start push button | D2 | Button between D2 and GND |
| LED or buzzer signal | D13 | Signal output; use suitable current limiting or a driver circuit |

The firmware configures D2 as `INPUT_PULLUP`. The button is therefore active when it connects D2 to GND.

## 3. Set the start delay

Do this after powering on or resetting the Arduino, before starting the robot.

1. Power on/reset the robot **without holding the button**.
2. The signal output gives the number of beeps/pulses matching the currently stored delay. For example, five pulses mean a 5-second delay.
3. The controller is now waiting for a button action.
4. **Press and hold the button for at least 1 second**, then release it. Three quick signal pulses indicate that Settings mode has opened.
5. Press and release the button the number of times matching the delay you want:
   - 1 tap = 1 second
   - 3 taps = 3 seconds
   - 5 taps = 5 seconds
   - 10 taps = 10 seconds
   - 15 taps = 15 seconds
6. Each accepted tap produces a short signal pulse. The tap count is also printed to the Serial Monitor.
7. To save the selected value, **press and hold the button for at least 1 second again**, then release it. The firmware stores the value in EEPROM and gives three confirmation beeps/pulses.

The maximum accepted tap count is 15. Additional taps are ignored.

### Automatic save

If no button tap is made for 15 seconds while Settings mode is open, the firmware closes Settings mode automatically. If at least one tap was registered, that value is saved. If no taps were registered, the previous value is kept.

## 4. Start the robot

After Settings mode has closed:

1. Make sure the robot is positioned safely and the wheels have clear space.
2. Press and release the button briefly (less than 1 second).
3. The robot runs the configured start countdown while scanning with its sensors.
4. At the end of the countdown, the Serial Monitor prints `GO` and the main robot behavior begins.

**Important:** A short press outside Settings mode starts the countdown. It does not open Settings mode.

## 5. Quick reference

| Action | Button operation | Firmware response |
|---|---|---|
| Open Settings | Hold for at least 1 second | Three quick signal pulses |
| Add one second | One short press/release | Adds one tap |
| Save and close Settings | Hold for at least 1 second | Saves tap count; three confirmation pulses |
| Start robot | One short press outside Settings | Starts countdown |
| Close Settings automatically | No taps for 15 seconds | Saves if one or more taps were made |

## 6. Sensor test mode

A separate sensor test is available:

1. Switch off/reset the Arduino.
2. Press and keep holding the button.
3. While holding it, power on or reset the Arduino.
4. Open the Serial Monitor at **115200 baud**.

The Serial Monitor prints the left, front, and right sensor readings in centimetres. A value of `200` means no echo was received within the configured timeout. D13 is activated when a target is detected within the configured sensor range.

The current sensor-test function runs continuously; it has no button-based exit. Reset or power-cycle the Arduino to leave this mode. For normal operation, restart without holding the button.

## 7. Troubleshooting

- **Settings does not open:** Make sure the button is between D2 and GND and hold it for at least 1 second.
- **A short press starts the countdown:** This is expected when Settings mode is not open. Reset the Arduino and enter Settings mode first.
- **The delay returns to 5 seconds:** The firmware uses 5 seconds when the EEPROM value is outside the valid 1–15 second range. Set and save a new value.
- **No audible beeps:** D13 is only the firmware signal pin. Check whether the installed indicator is an LED or a buzzer and whether its driver/wiring is appropriate.
- **Serial Monitor shows no text:** Select the correct serial port and set the baud rate to 115200.

## 8. Safety notes

- Keep hands, wires, and loose objects away from wheels and moving parts.
- During initial checks, secure the chassis so the wheels cannot drive the robot across the table or floor.
- Check motor-driver, motor, battery, and wiring ratings before applying power.
- The L293/L293D and XY-160D variants have different motor-driver hardware. Use the matching firmware and wiring guide for the installed driver.

---
Settings timing and behavior in this manual are based on the current source code. If the button logic or constants are changed in a future firmware revision, update this manual as well.
