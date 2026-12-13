# Shared firmware notes

Both variants retain the same supplied Robo Sumo control logic:

- Three ultrasonic sensor channels (left, front, right)
- Start/settings button on D2
- LED/buzzer signal output on D13
- EEPROM-stored start delay
- Opponent search, turn, and charge states

Only the driver-specific motor interface comments/documentation differ. The L293
variant uses the same enable and direction pin assignments, with D3 and D11 as
PWM enables. The L293 stop command disables the enable pins; this is a coast
condition, not active braking.

All pin assignments are read from the supplied source file. Battery and
regulator details were not present in that source, so they are intentionally
not invented here.
