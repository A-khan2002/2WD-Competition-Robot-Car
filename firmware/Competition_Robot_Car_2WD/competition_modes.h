#ifndef COMPETITION_MODES_H
#define COMPETITION_MODES_H

#include <Arduino.h>
#include "comp_motor.h"
#include "battery_monitor.h"
#include "perf_logger.h"

enum class CompMode : uint8_t {
    MANUAL = 0,
    PRACTICE,
    LINE_FOLLOW,
    OBSTACLE_COURSE,
    BALLOON_CHALLENGE,
    COMPETITION,
    ESTOP
};

class CompetitionManager {
public:
    CompetitionManager(CompMotor& motors, BatteryMonitor& battery, PerfLogger& logger);

    void begin();
    void handleCommand(const String& rawCmd);
    void handleDisconnect();
    void update();

    CompMode getMode() const { return _mode; }
    const char* getModeName() const;
    String buildTelemetryJson() const;

private:
    void setMode(CompMode mode, const char* logDetail);
    void sampleSensors();
    void runLineFollow();
    void runObstacleCourse();
    void runBalloonChallenge();
    float getActiveSpeedCap() const;

    CompMotor& _motors;
    BatteryMonitor& _battery;
    PerfLogger& _logger;

    CompMode _mode;
    uint8_t  _speedSetting;
    float    _steerGain;
    uint32_t _modeStartMs;
    uint32_t _lastCmdMs;
    uint32_t _lastSensorMs;
    bool     _hasCmd;
    uint32_t _estopCount;
    uint32_t _obstacleHits;
    uint32_t _balloonTouches;

    // Sensors
    float _distCm;
    bool  _irL, _irC, _irR;
    bool  _bumperHit;

    // Sub-states
    uint8_t  _subState;
    uint32_t _subStartMs;
    bool     _turnLeft;
};

#endif // COMPETITION_MODES_H
