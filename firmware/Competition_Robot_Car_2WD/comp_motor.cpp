#include "comp_motor.h"
#include <math.h>
#if defined(ESP32)
  #include <esp_arduino_version.h>
#endif

static float clampVal(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

CompMotor::CompMotor()
    : _left(0), _right(0),
      _invL(INVERT_LEFT), _invR(INVERT_RIGHT),
      _trimL(TRIM_LEFT), _trimR(TRIM_RIGHT) {}

void CompMotor::begin() {
    pinMode(PIN_MOTOR_LEFT_IN1, OUTPUT);
    pinMode(PIN_MOTOR_LEFT_IN2, OUTPUT);
    pinMode(PIN_MOTOR_RIGHT_IN1, OUTPUT);
    pinMode(PIN_MOTOR_RIGHT_IN2, OUTPUT);
    if (PIN_MOTOR_STBY != 255) {
        pinMode(PIN_MOTOR_STBY, OUTPUT);
        digitalWrite(PIN_MOTOR_STBY, LOW);
    }

#if defined(ESP32)
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(PIN_MOTOR_LEFT_PWM, PWM_FREQ_HZ, PWM_RESOLUTION);
    ledcAttach(PIN_MOTOR_RIGHT_PWM, PWM_FREQ_HZ, PWM_RESOLUTION);
  #else
    ledcSetup(PWM_CH_LEFT, PWM_FREQ_HZ, PWM_RESOLUTION);
    ledcAttachPin(PIN_MOTOR_LEFT_PWM, PWM_CH_LEFT);
    ledcSetup(PWM_CH_RIGHT, PWM_FREQ_HZ, PWM_RESOLUTION);
    ledcAttachPin(PIN_MOTOR_RIGHT_PWM, PWM_CH_RIGHT);
  #endif
#else
    pinMode(PIN_MOTOR_LEFT_PWM, OUTPUT);
    pinMode(PIN_MOTOR_RIGHT_PWM, OUTPUT);
#endif

    stop();
    if (PIN_MOTOR_STBY != 255) digitalWrite(PIN_MOTOR_STBY, HIGH);
}

void CompMotor::setCalibration(bool invL, bool invR, float trimL, float trimR) {
    _invL = invL;
    _invR = invR;
    _trimL = clampVal(trimL, 0.5f, 1.0f);
    _trimR = clampVal(trimR, 0.5f, 1.0f);
}

void CompMotor::setSpeeds(float leftPct, float rightPct, float maxCapPct) {
    const float cap = clampVal(maxCapPct, 10.0f, 100.0f);
    _left = clampVal(leftPct, -cap, cap);
    _right = clampVal(rightPct, -cap, cap);
    apply(PIN_MOTOR_LEFT_IN1, PIN_MOTOR_LEFT_IN2, PIN_MOTOR_LEFT_PWM, PWM_CH_LEFT, _left, _invL, _trimL);
    apply(PIN_MOTOR_RIGHT_IN1, PIN_MOTOR_RIGHT_IN2, PIN_MOTOR_RIGHT_PWM, PWM_CH_RIGHT, _right, _invR, _trimR);
}

void CompMotor::stop() {
    _left = 0; _right = 0;
    digitalWrite(PIN_MOTOR_LEFT_IN1, LOW);
    digitalWrite(PIN_MOTOR_LEFT_IN2, LOW);
    digitalWrite(PIN_MOTOR_RIGHT_IN1, LOW);
    digitalWrite(PIN_MOTOR_RIGHT_IN2, LOW);
    writePwm(PIN_MOTOR_LEFT_PWM, PWM_CH_LEFT, 0);
    writePwm(PIN_MOTOR_RIGHT_PWM, PWM_CH_RIGHT, 0);
}

void CompMotor::apply(uint8_t in1, uint8_t in2, uint8_t pwmPin, uint8_t ch,
                      float pct, bool inv, float trim) {
    float eff = pct * trim;
    if (inv) eff = -eff;
    if (fabsf(eff) < 1.0f) {
        digitalWrite(in1, LOW); digitalWrite(in2, LOW);
        writePwm(pwmPin, ch, 0);
        return;
    }
    digitalWrite(in1, eff > 0 ? HIGH : LOW);
    digitalWrite(in2, eff > 0 ? LOW : HIGH);
    const float scaled = MIN_EFFECTIVE_PWM +
                         (255.0f - MIN_EFFECTIVE_PWM) * (clampVal(fabsf(eff), 0.0f, 100.0f) / 100.0f);
    writePwm(pwmPin, ch, static_cast<uint8_t>(clampVal(scaled, 0.0f, 255.0f)));
}

void CompMotor::writePwm(uint8_t pin, uint8_t ch, uint8_t duty) {
#if defined(ESP32)
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    (void)ch; ledcWrite(pin, duty);
  #else
    (void)pin; ledcWrite(ch, duty);
  #endif
#else
    (void)ch; analogWrite(pin, duty);
#endif
}
