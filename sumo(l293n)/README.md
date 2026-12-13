# Robo Sumo — L293 / L293D

Use this variant with a compatible L293/L293D dual H-bridge module or correctly
wired IC.

- Firmware: `firmware/RoboSumo_L293.ino`
- Wiring: `hardware/wiring.md`
- Pin table: `hardware/pinout.csv`

The robot behavior and sensor logic are retained from the supplied firmware.
The motor interface uses the same enable/direction signal layout as the XY-160D
variant. Check the current rating carefully: L293D is typically rated for
600 mA continuous per channel. Confirm the exact chip/module marking and
datasheet before connecting the motors.
