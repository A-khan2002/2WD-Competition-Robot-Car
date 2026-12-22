#include "battery_monitor.h"

BatteryMonitor::BatteryMonitor()
    : _voltage(0.0f), _minVoltage(99.0f), _hasReading(false), _lastReadMs(0) {}

void BatteryMonitor::begin() {
    if (ENABLE_BATTERY_MONITOR) {
        pinMode(PIN_VBAT_ADC, INPUT);
    }
    _lastReadMs = millis();
}

void BatteryMonitor::update() {
    if (!ENABLE_BATTERY_MONITOR) return;
    const uint32_t now = millis();
    if ((now - _lastReadMs) < VBAT_INTERVAL_MS) return;
    _lastReadMs = now;

#if defined(ESP32)
    const int raw = analogRead(PIN_VBAT_ADC);
    const float pinV = (static_cast<float>(raw) / 4095.0f) * VBAT_ADC_REF_V;
#else
    const int raw = analogRead(PIN_VBAT_ADC);
    const float pinV = (static_cast<float>(raw) / 1023.0f) * 5.0f;
#endif

    const float v = pinV * VBAT_DIVIDER_RATIO;
    _voltage = _hasReading ? (_voltage * 0.7f + v * 0.3f) : v;
    _hasReading = true;
    if (_voltage > 1.0f && _voltage < _minVoltage) {
        _minVoltage = _voltage;
    }
}
