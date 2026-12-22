#ifndef PERF_LOGGER_H
#define PERF_LOGGER_H

#include <Arduino.h>
#include "config.h"

struct PerfEvent {
    uint32_t timeMs;
    char tag[12];
    char detail[24];
};

// Fixed-size RAM ring buffer for match/practice performance logging.
class PerfLogger {
public:
    PerfLogger();
    void clear();
    void log(const char* tag, const char* detail);
    void dumpToSerial() const;
    String getRecentJson(uint8_t maxItems = 6) const;
    uint32_t getTotalEvents() const { return _total; }

private:
    PerfEvent _buf[PERF_LOG_CAPACITY];
    uint8_t _head;
    uint8_t _count;
    uint32_t _total;
};

#endif // PERF_LOGGER_H
