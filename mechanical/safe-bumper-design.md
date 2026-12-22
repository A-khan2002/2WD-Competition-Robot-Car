# Safe Passive Bumper Design — Balloon Target Challenge

## Safety Commitment
This competition robot car is designed strictly for **safe educational robotics events**:
- **NO** sharp blades, needles, pins, or metal spikes
- **NO** cutting discs or spinning attachments
- **NO** weaponized actuators or spring-loaded projectiles

## Recommended Passive Soft Bumper
1. **Material:** Rounded EVA craft foam strip or soft silicone bumper glued/bolted onto a curved cardboard, ABS, or 3D-printed PLA front arc (~140 mm wide × 25 mm tall).
2. **Mounting:** Attached to the front two mounting slots of the acrylic 2WD chassis using M3 nylon standoffs — keep clear of the `HC-SR04` transducer cones!
3. **Challenge Scoring Rule:** The robot scores by **gently contacting, pushing, or moving** a balloon target across a boundary line (or pressing an optional low-force micro-switch bumper pad), **not** by puncturing it with a sharp object.
4. **Optional Contact Switch:** Wire a standard lever micro-switch behind the floating foam bar to `GPIO 23` ↔ `GND` and set `ENABLE_BUMPER_SWITCH = true` in `config.h`.
