#include "perf_logger.h"
#include <string.h>

PerfLogger::PerfLogger() : _head(0), _count(0), _total(0) {}

void PerfLogger::clear() {
    _head = 0;
    _count = 0;
    _total = 0;
}

void PerfLogger::log(const char* tag, const char* detail) {
    PerfEvent& ev = _buf[_head];
    ev.timeMs = millis();
    strncpy(ev.tag, tag ? tag : "EVT", sizeof(ev.tag) - 1);
    ev.tag[sizeof(ev.tag) - 1] = '\0';
    strncpy(ev.detail, detail ? detail : "", sizeof(ev.detail) - 1);
    ev.detail[sizeof(ev.detail) - 1] = '\0';

    _head = (_head + 1) % PERF_LOG_CAPACITY;
    if (_count < PERF_LOG_CAPACITY) ++_count;
    ++_total;

    Serial.print("[LOG ");
    Serial.print(ev.timeMs);
    Serial.print("ms] ");
    Serial.print(ev.tag);
    Serial.print(": ");
    Serial.println(ev.detail);
}

void PerfLogger::dumpToSerial() const {
    Serial.println("--- PERFORMANCE LOG DUMP ---");
    for (uint8_t i = 0; i < _count; ++i) {
        uint8_t idx = (_head + PERF_LOG_CAPACITY - _count + i) % PERF_LOG_CAPACITY;
        Serial.print(_buf[idx].timeMs);
        Serial.print("ms | ");
        Serial.print(_buf[idx].tag);
        Serial.print(" | ");
        Serial.println(_buf[idx].detail);
    }
    Serial.println("----------------------------");
}

String PerfLogger::getRecentJson(uint8_t maxItems) const {
    String out = "[";
    uint8_t n = (_count < maxItems) ? _count : maxItems;
    for (uint8_t i = 0; i < n; ++i) {
        if (i > 0) out += ",";
        uint8_t idx = (_head + PERF_LOG_CAPACITY - n + i) % PERF_LOG_CAPACITY;
        out += "{\"t\":";
        out += String(_buf[idx].timeMs);
        out += ",\"k\":\"";
        out += _buf[idx].tag;
        out += "\",\"d\":\"";
        out += _buf[idx].detail;
        out += "\"}";
    }
    out += "]";
    return out;
}
