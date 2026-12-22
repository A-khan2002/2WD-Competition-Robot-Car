# 2WD Competition Robot Car

One small robot, six modes for classroom competitions: from speed-limited practice to timed matches and a soft-bumper balloon challenge.

![2WD Competition Robot Car, labelled top-view illustration](assets/images/2wd-competition-robot-car-illustration.png)

*Illustration of the parts and their approximate positions. It is not a photo of a built robot.*

**[Project website](https://a-khan2002.github.io/2WD-Competition-Robot-Car/)** · **[Try the control page in your browser](https://a-khan2002.github.io/2WD-Competition-Robot-Car/web-interface/)** (simulated values)

> **Status:** The control logic passes its Python tests (4 of 4). The ESP32 firmware has **not been compiled or run on a physical car** for this release, so build it, check it with the wheels lifted, and work through the hardware checklist first. See [test plan and results](docs/test-plan-and-results.md).

## Contents

- [Overview](#overview)
- [Features](#features)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [Software and architecture](#software-and-architecture)
- [Installation and setup](#installation-and-setup)
- [Running the car](#running-the-car)
- [Simulation and tests](#simulation-and-tests)
- [Applications](#applications)
- [Limitations](#limitations)
- [Future improvements](#future-improvements)
- [References and licence](#references-and-licence)

## Overview

This version of the 2WD car is made for educational robotics events. It adds a match timer, separate speed limits, steering response, event logging and optional battery protection. The balloon challenge uses a passive foam bumper only: no blades, needles or spinning parts.

## Features

- Six modes: Manual, Practice, Timed Competition, Line Follow, Obstacle Course, Balloon Challenge
- Practice is limited to 55% speed, competition to 90%
- 120-second match timer that returns the car to Manual
- Proportional line steering with three IR sensors, and stop when the line is lost
- 24-entry event log on the dashboard and over serial
- Optional battery monitor: warning at 6.8 V, latched stop at 6.2 V
- Latched Emergency Stop and 600 ms watchdog in the driven modes

## How it works

1. The operator picks a mode on the phone. Every mode change stops the motors first.
2. In Manual, Practice and Timed modes, held buttons drive the car within that mode's speed limit.
3. In Line Follow, the position error from three IR sensors changes the left / right speed.
4. In Obstacle Course, an object closer than 24 cm triggers reverse for 320 ms and a turn for 450 ms, alternating sides.
5. In Balloon Challenge, the car approaches at 45%, pushes for 700 ms with the foam bumper and backs away.
6. Each event is written to a ring buffer and the latest four are shown on the dashboard.

## Hardware

| Part | Qty |
|---|---|
| ESP32 board (NodeMCU-32S or DevKit V1) | 1 |
| TB6612FNG dual motor driver (or L298N / L293D) | 1 |
| 2WD acrylic chassis with caster | 1 |
| DC geared TT motor with wheel | 2 |
| 4 x AA holder, or 2S 18650 pack with BMS (recommended) | 1 |
| Power switch and 2 A fuse | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| 1 kΩ and 2 kΩ resistor (ECHO divider, required) | 1 each |
| TCRT5000 IR line sensor module | 3 |
| Soft foam or silicone front bumper | 1 |
| Micro-switch for the bumper (optional) | 1 |
| 100 kΩ and 33 kΩ resistor for battery monitoring (optional) | 1 each |

### Main connections

| ESP32 pin | Connects to | Purpose |
|---|---|---|
| GPIO 25 | PWMA | Left motor speed, 20 kHz PWM |
| GPIO 26 / 27 | AIN1 / AIN2 | Left motor direction |
| GPIO 14 | PWMB | Right motor speed, 20 kHz PWM |
| GPIO 32 / 33 | BIN1 / BIN2 | Right motor direction |
| GPIO 13 | STBY | Driver enable, LOW while booting |
| GPIO 18 | HC-SR04 TRIG | 3.3 V trigger |
| GPIO 19 | HC-SR04 ECHO | Through a 1 kΩ / 2 kΩ divider (5 V to 3.3 V) |
| GPIO 34 / 35 / 36 | IR left / centre / right | Power at 3.3 V |
| GPIO 23 | Bumper switch to GND | Optional |
| GPIO 39 | Battery divider | Optional, 100 kΩ / 33 kΩ |

All grounds must be connected together. Full details: [bill of materials](hardware/component-list/BOM.md) and [wiring guide](hardware/wiring/wiring-guide.md).

## Software and architecture

![System architecture: inputs, ESP32 firmware modules and outputs](assets/images/2wd-competition-robot-car-architecture.svg)

| Module | Job |
|---|---|
| `Competition_Robot_Car_2WD.ino` | Wi-Fi, WebSocket and main loop |
| `config.h` | Pins, speed limits, match time, options |
| `competition_modes` | Mode state machine and sensors |
| `comp_motor` | H-bridge control and calibration |
| `battery_monitor` | Filtered voltage, warning and cut-off |
| `perf_logger` | Ring-buffer event log |
| `web_ui.h` | Dashboard stored in flash |

The firmware is Arduino C++ for the ESP32 (core 2.x or 3.x) and uses the `links2004/WebSockets` library. The control page is plain HTML, CSS and JavaScript. More in [docs/architecture.md](docs/architecture.md).

```text
2WD-Competition-Robot-Car/
├── firmware/Competition_Robot_Car_2WD/   ESP32 firmware (Arduino IDE and PlatformIO)
├── web-interface/        control page with browser demo
├── hardware/             parts list and wiring
├── simulation/proteus/   Arduino Uno simulation sketch and guide
├── tests/                control-logic tests in Python
├── docs/                 architecture, setup, test results
├── assets/               images and website style
└── index.html            project website
```

## Installation and setup

1. Wire the car as described in the [wiring guide](hardware/wiring/wiring-guide.md).
2. Open `firmware/Competition_Robot_Car_2WD/config.h`, choose the motor driver and set your own access-point password (at least 8 characters). Do not commit real passwords.
3. **PlatformIO:**

   ```bash
   pio run -e nodemcu-32s -t upload
   pio device monitor -b 115200
   ```

   **Arduino IDE:** install the Espressif ESP32 boards package and the **WebSockets** library by Markus Sattler, then open `firmware/Competition_Robot_Car_2WD/Competition_Robot_Car_2WD.ino`.

Step-by-step instructions: [docs/setup-guide.md](docs/setup-guide.md).

## Running the car

1. Lift both wheels off the table for the first test.
2. Join the Wi-Fi network `2WD-Comp-Robot` and open `http://192.168.4.1` (not `https`).
3. Test Emergency Stop and Reset first, then each direction.
4. Put the car on an open floor.

- [Safe bumper design](mechanical/safe-bumper-design.md)

## Simulation and tests

```bash
python tests/test_logic.py
```

The 4 tests mirror the control logic in Python. They do not compile or run the C++ firmware. For a circuit simulation, `simulation/proteus/arduino_uno_competition_sim/` contains an Arduino Uno sketch, because Proteus cannot simulate ESP32 Wi-Fi. See the [simulation guide](simulation/proteus/README.md).

## Applications

- School and club robotics events
- Comparing manual and automatic driving on one platform
- Teaching proportional control with a visible result

## Limitations

- Obstacle Course stops whenever the sensor gets no echo, including in large open spaces.
- In the automatic modes the car keeps running if the phone disconnects.
- Battery monitoring and the bumper switch are off by default.
- The access point is open by default; set a password in `config.h`.
- The firmware is not compiled or hardware-tested yet.

## Future improvements

- 8-channel reflectance sensor for smoother line following
- Full PID line control
- Lap timing with a start / finish marker

## References and licence

The code in this repository is licensed under the [MIT License](LICENSE). External libraries keep their own licences. Projects that were consulted are listed in [references/REFERENCES.md](references/REFERENCES.md); no code or images were copied from them.

Related: [2WD Wi-Fi Robot Car](https://github.com/A-khan2002/2WD-WiFi-Robot-Car) · [2WD Autonomous Robot Car](https://github.com/A-khan2002/2WD-Autonomous-Robot-Car) · [Embedded projects collection](https://github.com/A-khan2002/projects)
