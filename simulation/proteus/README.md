# Proteus Simulation Guide — 2WD Competition Robot Car

> **Honest Limitation:** Proteus cannot simulate ESP32 Wi-Fi/WebSockets. Use `arduino_uno_competition_sim/arduino_uno_competition_sim.ino` on an Arduino Uno (`16 MHz`) model to validate motor steering, proportional line following, obstacle reaction, and soft-bumper contact switch logic.

| Uno Pin | Proteus Part | Purpose |
|---|---|---|
| `D5/D7/D8` | `L293D` Ch A + `MOTOR-DC` | Left motor |
| `D6/D9/D10` | `L293D` Ch B + `MOTOR-DC` | Right motor |
| `D3/D2` | `HC-SR04` / pulse gen | Obstacle sensor |
| `A0/A1/A2` | `LOGICSTATE` toggles | 3-ch IR line sensors (active LOW) |
| `D4` | Pushbutton to `GND` | Passive soft-bumper contact switch |
| `D0/D1` | `VIRTUAL TERMINAL` (`9600`) | Switch modes (`1/2/3/4/E/X`) |
