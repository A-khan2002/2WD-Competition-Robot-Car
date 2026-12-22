# Test Plan & Results — 2WD Competition Robot Car

| Test ID | Description | Expected Result | Actual Result | Status | Method | Notes |
|---|---|---|---|---|---|---|
| SW-01 | Practice vs Competition speed caps | Practice capped at 55%, Comp at 90% | Passed in `tests/test_logic.py` (4/4 tests ok, 0.001s) | **PASS** | Software sim | Verified with Python 3.11.9 |
| SW-02 | Proportional line-follow error math | Left/right sensors steer proportionally; all-off stops | Passed in `tests/test_logic.py` | **PASS** | Software sim | — |
| SW-03 | Battery divider & cutoff logic | Warns below 6.80 V, E-Stops below 6.20 V | Passed in `tests/test_logic.py` | **PASS** | Software sim | — |
| SW-04 | Performance ring buffer & static/JS check | Retains recent N events; valid C++/JS structure | Passed `tests/test_logic.py` + static validator (`ERRORS=0`) | **PASS** | Software sim / JS check | — |
| CMP-01 | ESP32 / Uno firmware compile | Clean build | Not executed | **UNCOMPILED** | Compiler | Tools not installed |
| SIM-01 | Proteus Stage A Uno sim | Mode switching `1/2/3/4/E/X` verified | Not executed | **NOT RUN** | Proteus | Guide in `simulation/proteus/README.md` |
| HW-01 | Safe bumper balloon contact | Soft foam pushes target without sharp parts | — | PENDING | Physical hardware | Verify safety inspection |
| HW-02 | Timed match cutoff | Stops & returns to `MANUAL` at `MATCH_DURATION_SEC` | — | PENDING | Physical hardware | — |
| HW-03 | Battery cutoff test (bench PSU) | Latches `ESTOP` below `6.20 V` | — | PENDING | Physical hardware | Requires divider wired |
