#ifndef COMP_MOTOR_H
#define COMP_MOTOR_H

#include <Arduino.h>
#include "config.h"

class CompMotor {
public:
    CompMotor();
    void begin();
    void setSpeeds(float leftPct, float rightPct, float maxCapPct);
    void stop();
    void setCalibration(bool invL, bool invR, float trimL, float trimR);

    float getLeft() const { return _left; }
    float getRight() const { return _right; }

private:
    void apply(uint8_t in1, uint8_t in2, uint8_t pwmPin, uint8_t ch,
               float pct, bool inv, float trim);
    void writePwm(uint8_t pin, uint8_t ch, uint8_t duty);

    float _left;
    float _right;
    bool _invL;
    bool _invR;
    float _trimL;
    float _trimR;
};

#endif // COMP_MOTOR_H
