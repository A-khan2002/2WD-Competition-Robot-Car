# Architecture — 2WD Competition Robot Car

- `config.h`: Driver selector, pin mapping, speed caps (`MAX_SPEED_PRACTICE`, `MAX_SPEED_COMPETITION`), timer (`MATCH_DURATION_SEC`), battery divider ratio, thresholds.
- `comp_motor.h/.cpp`: Hardware-abstracted dual motor driver with ESP32 Core 2.x/3.x PWM compatibility and calibration trims.
- `battery_monitor.h/.cpp`: Filtered ADC voltage reader with low-battery warning (`VBAT_WARN_V`) and critical cutoff E-Stop (`VBAT_CUTOFF_V`).
- `perf_logger.h/.cpp`: Fixed-size RAM ring buffer logging mode switches, obstacles, balloon touches, E-Stops, and battery faults. Exportable over Serial (`LOGDUMP`) and WebSocket JSON.
- `competition_modes.h/.cpp`: Clean FSM isolating `MANUAL`, `PRACTICE`, `LINE_FOLLOW` (proportional error steering), `OBSTACLE_COURSE`, `BALLOON_CHALLENGE` (passive soft bumper), `COMPETITION` (timed match), and latched `ESTOP`.
- `web_ui.h`: Live mobile dashboard with 6 mode selectors, speed & steering response sliders, telemetry tiles, event log viewer, and E-Stop.
