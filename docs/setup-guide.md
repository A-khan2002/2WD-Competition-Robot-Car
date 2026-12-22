# Setup & Upload Guide — 2WD Competition Robot Car

## Arduino IDE
1. Install ESP32 board package (`https://espressif.github.io/arduino-esp32/package_esp32_index.json`).
2. Install **WebSockets** by Markus Sattler (`links2004/WebSockets`).
3. Open `firmware/Competition_Robot_Car_2WD/Competition_Robot_Car_2WD.ino`.
4. Enable/disable optional hardware in `config.h` (`ENABLE_LINE_SENSORS`, `ENABLE_BUMPER_SWITCH`, `ENABLE_BATTERY_MONITOR`).
5. Upload to **NodeMCU-32S** or **ESP32 Dev Module**.

## PlatformIO
```bash
pio run -e nodemcu-32s -t upload
pio device monitor -b 115200
```

## Operation
Connect phone to `2WD-Comp-Robot` and browse to `http://192.168.4.1`. Start in **PRACTICE** mode (55% speed cap) before switching to **COMP TIMED**.
