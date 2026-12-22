# Bill of Materials — 2WD Competition Robot Car

- Base 2WD kit + ESP32 (`NodeMCU-32S`) + `TB6612FNG` (or `L298N`)
- 1× `HC-SR04` ultrasonic sensor + `1kΩ`/`2kΩ` voltage divider (mandatory on ESP32 `ECHO`)
- 3× `TCRT5000` IR line-following sensors (3.3 V supplied)
- Passive soft-foam / silicone front bumper strip (no sharp parts!) + optional micro-switch (`GPIO 23` ↔ `GND`)
- Optional battery monitor divider: `100kΩ` + `33kΩ` resistors → `GPIO 39` (`ADC1_CH3`)
- Recommended power: 2S 18650 Li-Ion pack + BMS + 2 A fuse + 5 V/3 A buck converter + 470 µF decoupling cap
