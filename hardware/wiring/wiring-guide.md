# Wiring Guide — 2WD Competition Robot Car

| Subsystem | ESP32 Pin(s) | Notes |
|---|---|---|
| Left motor (`TB6612FNG` / `L298N`) | `PWMA=25`, `AIN1=26`, `AIN2=27` | 20 kHz PWM |
| Right motor (`TB6612FNG` / `L298N`) | `PWMB=14`, `BIN1=32`, `BIN2=33` | 20 kHz PWM |
| `STBY` (`TB6612FNG` only) | `GPIO 13` | LOW during init |
| `HC-SR04` (`TRIG` / `ECHO`) | `GPIO 18` / `GPIO 19` | **1kΩ/2kΩ divider on ECHO!** |
| IR Line Array (`L/C/R`) | `GPIO 34 / 35 / 36` | Input-only pins, power at `3.3V` |
| Soft Bumper Switch *(optional)* | `GPIO 23` → switch → `GND` | Set `ENABLE_BUMPER_SWITCH = true` |
| Battery ADC *(optional)* | `GPIO 39` (`100kΩ` top / `33kΩ` GND) | Set `ENABLE_BATTERY_MONITOR = true`; max safe input ~13 V |
| Common Ground | `GND` | Tie ESP32, driver, sensors, buck, and battery `-` |
