# Robo Sumo

Autonomous Robo Sumo robot project with two motor-driver variants: L293/L293D and XY-160D.

- `sumo(l293n)/` — L293/L293D firmware and wiring
- `sumo(xy160d)/` — XY-160D firmware and wiring
- `mechanical/` — 3D model
- `docs/` — shared documentation
- `media/` — robot preview

Check motor-driver current limits and the exact module pinout before powering motors. The L293/L293D variant may not suit motors whose stall current exceeds the driver's rating.
