#ifndef BATTERY_MONITOR_H
#define BATTERY_MONITOR_H

#include <Arduino.h>
#include "config.h"

class BatteryMonitor {
public:
    BatteryMonitor();
    void begin();
    void update();

    bool isEnabled() const { return ENABLE_BATTERY_MONITOR; }
    float getVoltage() const { return _voltage; }
    float getMinVoltage() const { return _minVoltage; }
    bool isLowWarning() const { return ENABLE_BATTERY_MONITOR && _hasReading && _voltage < VBAT_WARN_V; }
    bool isCriticalCutoff() const { return ENABLE_BATTERY_MONITOR && _hasReading && _voltage < VBAT_CUTOFF_V; }

private:
    float _voltage;
    float _minVoltage;
    bool _hasReading;
    uint32_t _lastReadMs;
};

#endif // BATTERY_MONITOR_H
