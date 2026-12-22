#include "competition_modes.h"
#include "config.h"

CompetitionManager::CompetitionManager(CompMotor& motors, BatteryMonitor& battery, PerfLogger& logger)
    : _motors(motors), _battery(battery), _logger(logger),
      _mode(CompMode::MANUAL), _speedSetting(DEFAULT_DRIVE_SPEED),
      _steerGain(DEFAULT_STEER_GAIN), _modeStartMs(0), _lastCmdMs(0),
      _lastSensorMs(0), _hasCmd(false), _estopCount(0), _obstacleHits(0),
      _balloonTouches(0), _distCm(-1.0f), _irL(false), _irC(false),
      _irR(false), _bumperHit(false), _subState(0), _subStartMs(0),
      _turnLeft(true) {}

void CompetitionManager::begin() {
    pinMode(PIN_US_TRIG, OUTPUT);
    digitalWrite(PIN_US_TRIG, LOW);
    pinMode(PIN_US_ECHO, INPUT);
    if (ENABLE_LINE_SENSORS) {
        pinMode(PIN_IR_LEFT, INPUT);
        pinMode(PIN_IR_CENTER, INPUT);
        pinMode(PIN_IR_RIGHT, INPUT);
    }
    if (ENABLE_BUMPER_SWITCH) {
        pinMode(PIN_BUMPER_SWITCH, INPUT_PULLUP);
    }
    _motors.stop();
    _logger.log("BOOT", "Ready (motors STOP)");
}

const char* CompetitionManager::getModeName() const {
    switch (_mode) {
        case CompMode::MANUAL:            return "MANUAL";
        case CompMode::PRACTICE:          return "PRACTICE";
        case CompMode::LINE_FOLLOW:       return "LINE_FOLLOW";
        case CompMode::OBSTACLE_COURSE:   return "OBSTACLE_COURSE";
        case CompMode::BALLOON_CHALLENGE: return "BALLOON_CHALLENGE";
        case CompMode::COMPETITION:       return "COMPETITION";
        case CompMode::ESTOP:             return "ESTOP";
        default:                          return "UNKNOWN";
    }
}

float CompetitionManager::getActiveSpeedCap() const {
    if (_mode == CompMode::PRACTICE) return static_cast<float>(MAX_SPEED_PRACTICE);
    return static_cast<float>(MAX_SPEED_COMPETITION);
}

void CompetitionManager::setMode(CompMode mode, const char* logDetail) {
    _motors.stop();
    _mode = mode;
    _modeStartMs = millis();
    _subState = 0;
    _subStartMs = _modeStartMs;
    _logger.log("MODE", logDetail);
}

void CompetitionManager::handleCommand(const String& rawCmd) {
    String cmd = rawCmd;
    cmd.trim();
    cmd.toUpperCase();
    if (!cmd.length()) return;

    if (cmd == "ESTOP") {
        ++_estopCount;
        setMode(CompMode::ESTOP, "OPERATOR_ESTOP");
        return;
    }
    if (cmd == "RESET") {
        setMode(CompMode::MANUAL, "RESET_TO_MANUAL");
        return;
    }
    if (cmd == "LOGDUMP") {
        _logger.dumpToSerial();
        return;
    }
    if (_mode == CompMode::ESTOP) {
        _motors.stop();
        return;
    }

    if (cmd == "MODE:MANUAL")       { setMode(CompMode::MANUAL, "MANUAL"); return; }
    if (cmd == "MODE:PRACTICE")     { setMode(CompMode::PRACTICE, "PRACTICE"); return; }
    if (cmd == "MODE:LINE")         { setMode(CompMode::LINE_FOLLOW, "LINE_FOLLOW"); return; }
    if (cmd == "MODE:OBSTACLE")     { setMode(CompMode::OBSTACLE_COURSE, "OBSTACLE"); return; }
    if (cmd == "MODE:BALLOON")      { setMode(CompMode::BALLOON_CHALLENGE, "BALLOON_SOFT"); return; }
    if (cmd == "MODE:COMPETITION")  { setMode(CompMode::COMPETITION, "COMP_TIMED"); return; }

    if (cmd.startsWith("SPEED:")) {
        int val = cmd.substring(6).toInt();
        int cap = static_cast<int>(getActiveSpeedCap());
        if (val < 15) val = 15;
        if (val > cap) val = cap;
        _speedSetting = static_cast<uint8_t>(val);
        return;
    }
    if (cmd.startsWith("STEER:")) {
        float g = cmd.substring(6).toFloat();
        if (g < 0.30f) g = 0.30f;
        if (g > 1.00f) g = 1.00f;
        _steerGain = g;
        return;
    }
    if (cmd.startsWith("CAL:")) {
        int c1 = cmd.indexOf(',', 4);
        int c2 = (c1 >= 0) ? cmd.indexOf(',', c1 + 1) : -1;
        int c3 = (c2 >= 0) ? cmd.indexOf(',', c2 + 1) : -1;
        if (c1 > 0 && c2 > 0 && c3 > 0) {
            _motors.setCalibration(
                cmd.substring(4, c1).toInt() != 0,
                cmd.substring(c1 + 1, c2).toInt() != 0,
                cmd.substring(c2 + 1, c3).toFloat(),
                cmd.substring(c3 + 1).toFloat()
            );
            _logger.log("CAL", "Updated");
        }
        return;
    }

    // Driving commands apply in MANUAL, PRACTICE, and COMPETITION modes.
    if (_mode != CompMode::MANUAL && _mode != CompMode::PRACTICE && _mode != CompMode::COMPETITION) {
        return;
    }

    _lastCmdMs = millis();
    _hasCmd = true;
    const float cap = getActiveSpeedCap();
    const float spd = (_speedSetting < cap) ? _speedSetting : cap;
    const float turn = spd * _steerGain;

    if (cmd == "FWD")        _motors.setSpeeds(spd, spd, cap);
    else if (cmd == "REV")   _motors.setSpeeds(-spd, -spd, cap);
    else if (cmd == "LEFT")  _motors.setSpeeds(-turn, turn, cap);
    else if (cmd == "RIGHT") _motors.setSpeeds(turn, -turn, cap);
    else if (cmd == "STOP")  _motors.stop();
}

void CompetitionManager::handleDisconnect() {
    if (_mode == CompMode::MANUAL || _mode == CompMode::PRACTICE || _mode == CompMode::COMPETITION) {
        _motors.stop();
        _logger.log("COMM", "DISCONNECTED_STOP");
    }
}

void CompetitionManager::sampleSensors() {
    if (ENABLE_LINE_SENSORS) {
        const int act = IR_LINE_ACTIVE_LOW ? LOW : HIGH;
        _irL = (digitalRead(PIN_IR_LEFT) == act);
        _irC = (digitalRead(PIN_IR_CENTER) == act);
        _irR = (digitalRead(PIN_IR_RIGHT) == act);
    }
    if (ENABLE_BUMPER_SWITCH) {
        _bumperHit = (digitalRead(PIN_BUMPER_SWITCH) == LOW);
    }

    const uint32_t now = millis();
    if ((now - _lastSensorMs) < US_INTERVAL_MS) return;
    _lastSensorMs = now;

    digitalWrite(PIN_US_TRIG, LOW); delayMicroseconds(2);
    digitalWrite(PIN_US_TRIG, HIGH); delayMicroseconds(10);
    digitalWrite(PIN_US_TRIG, LOW);
    unsigned long dur = pulseIn(PIN_US_ECHO, HIGH, US_TIMEOUT_US);
    if (dur == 0) {
        _distCm = -1.0f;
    } else {
        float cm = static_cast<float>(dur) * 0.0343f * 0.5f;
        _distCm = (cm >= 2.0f && cm <= 350.0f) ? cm : -1.0f;
    }
}

void CompetitionManager::update() {
    sampleSensors();

    if (_battery.isCriticalCutoff()) {
        if (_mode != CompMode::ESTOP) {
            _logger.log("BATT", "CRITICAL_CUTOFF");
            setMode(CompMode::ESTOP, "LOW_BATTERY_ESTOP");
        }
        _motors.stop();
        return;
    }

    if (_mode == CompMode::ESTOP) {
        _motors.stop();
        return;
    }

    // Match timer enforcement for timed competition mode
    if (_mode == CompMode::COMPETITION &&
        (millis() - _modeStartMs) >= (MATCH_DURATION_SEC * 1000UL)) {
        setMode(CompMode::MANUAL, "MATCH_TIME_UP");
        return;
    }

    switch (_mode) {
        case CompMode::MANUAL:
        case CompMode::PRACTICE:
        case CompMode::COMPETITION:
            if (!_hasCmd || (millis() - _lastCmdMs) > CMD_WATCHDOG_MS) {
                _motors.stop();
            }
            break;
        case CompMode::LINE_FOLLOW:
            runLineFollow();
            break;
        case CompMode::OBSTACLE_COURSE:
            runObstacleCourse();
            break;
        case CompMode::BALLOON_CHALLENGE:
            runBalloonChallenge();
            break;
        default:
            _motors.stop();
            break;
    }
}

void CompetitionManager::runLineFollow() {
    if (!ENABLE_LINE_SENSORS) { _motors.stop(); return; }
    // Weighted position error: -1 (left), 0 (center), +1 (right)
    int activeCount = (_irL ? 1 : 0) + (_irC ? 1 : 0) + (_irR ? 1 : 0);
    if (activeCount == 0) {
        _motors.stop();
        return;
    }
    float err = ((_irR ? 1.0f : 0.0f) - (_irL ? 1.0f : 0.0f)) / static_cast<float>(activeCount);
    float corr = err * LINE_KP_STEER;
    _motors.setSpeeds(LINE_BASE_SPEED_PCT + corr, LINE_BASE_SPEED_PCT - corr, MAX_SPEED_COMPETITION);
}

void CompetitionManager::runObstacleCourse() {
    const uint32_t elapsed = millis() - _subStartMs;
    if (_distCm < 0.0f) {
        _motors.stop();
        return;
    }
    if (_subState == 0) { // Forward
        if (_distCm < OBSTACLE_AVOID_CM) {
            ++_obstacleHits;
            _logger.log("OBST", "AVOID_START");
            _subState = 1;
            _subStartMs = millis();
        } else {
            _motors.setSpeeds(OBSTACLE_SPEED_PCT, OBSTACLE_SPEED_PCT, MAX_SPEED_COMPETITION);
        }
    } else if (_subState == 1) { // Reverse
        _motors.setSpeeds(-45, -45, MAX_SPEED_COMPETITION);
        if (elapsed >= 320) { _subState = 2; _subStartMs = millis(); }
    } else { // Turn
        _motors.setSpeeds(_turnLeft ? -48 : 48, _turnLeft ? 48 : -48, MAX_SPEED_COMPETITION);
        if (elapsed >= 450) { _turnLeft = !_turnLeft; _subState = 0; _subStartMs = millis(); }
    }
}

// Safe passive soft-bumper balloon challenge (NO sharp attachments or blades!).
void CompetitionManager::runBalloonChallenge() {
    const uint32_t elapsed = millis() - _subStartMs;
    if (_subState == 0) { // Gentle search/approach forward
        if (_bumperHit || (_distCm > 0.0f && _distCm < BALLOON_DETECT_CM)) {
            ++_balloonTouches;
            _logger.log("BLN", "TARGET_CONTACT");
            _subState = 1;
            _subStartMs = millis();
        } else {
            _motors.setSpeeds(BALLOON_APPROACH_PCT, BALLOON_APPROACH_PCT, MAX_SPEED_COMPETITION);
        }
    } else if (_subState == 1) { // Short gentle push with soft foam bumper
        _motors.setSpeeds(BALLOON_PUSH_PCT, BALLOON_PUSH_PCT, MAX_SPEED_COMPETITION);
        if (elapsed >= BALLOON_PUSH_MS) { _subState = 2; _subStartMs = millis(); }
    } else if (_subState == 2) { // Back clear and turn for next target
        _motors.setSpeeds(-45, -45, MAX_SPEED_COMPETITION);
        if (elapsed >= 300) { _subState = 0; _subStartMs = millis(); }
    }
}

String CompetitionManager::buildTelemetryJson() const {
    const uint32_t elapsedSec = (millis() - _modeStartMs) / 1000UL;
    String json;
    json.reserve(380);
    json += "{\"mode\":\"";
    json += getModeName();
    json += "\",\"distCm\":";
    json += String(_distCm, 1);
    json += ",\"ir\":[";
    json += (_irL ? "1," : "0,");
    json += (_irC ? "1," : "0,");
    json += (_irR ? "1]" : "0]");
    json += ",\"vbat\":";
    json += String(_battery.getVoltage(), 2);
    json += ",\"vbatEn\":";
    json += (_battery.isEnabled() ? "true" : "false");
    json += ",\"vbatLow\":";
    json += (_battery.isLowWarning() ? "true" : "false");
    json += ",\"sec\":";
    json += String(elapsedSec);
    json += ",\"obst\":";
    json += String(_obstacleHits);
    json += ",\"bln\":";
    json += String(_balloonTouches);
    json += ",\"estops\":";
    json += String(_estopCount);
    json += ",\"logs\":";
    json += _logger.getRecentJson(4);
    json += "}";
    return json;
}
