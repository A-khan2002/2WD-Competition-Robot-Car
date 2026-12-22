#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

// =============================================================================
// 2WD Safe Educational Competition Robot Car — Configuration
// =============================================================================
// SAFETY POLICY: Passive soft foam/rounded bumper ONLY for balloon challenges.
// No blades, needles, cutting discs, spinning weapons, or hazardous actuators.
// =============================================================================

#define MOTOR_DRIVER_TB6612FNG 1
#define MOTOR_DRIVER_L298N     2
#define MOTOR_DRIVER_TYPE      MOTOR_DRIVER_TB6612FNG

// ESP32 Motor Pins
static constexpr uint8_t PIN_MOTOR_LEFT_PWM  = 25;
static constexpr uint8_t PIN_MOTOR_LEFT_IN1  = 26;
static constexpr uint8_t PIN_MOTOR_LEFT_IN2  = 27;
static constexpr uint8_t PIN_MOTOR_RIGHT_PWM = 14;
static constexpr uint8_t PIN_MOTOR_RIGHT_IN1 = 32;
static constexpr uint8_t PIN_MOTOR_RIGHT_IN2 = 33;
#if MOTOR_DRIVER_TYPE == MOTOR_DRIVER_TB6612FNG
  static constexpr uint8_t PIN_MOTOR_STBY    = 13;
#else
  static constexpr uint8_t PIN_MOTOR_STBY    = 255;
#endif

// Ultrasonic Sensor (HC-SR04 with 1kΩ/2kΩ voltage divider on ECHO!)
static constexpr uint8_t  PIN_US_TRIG            = 18;
static constexpr uint8_t  PIN_US_ECHO            = 19;
static constexpr uint32_t US_TIMEOUT_US          = 25000;
static constexpr uint32_t US_INTERVAL_MS         = 60;

// Optional 3-Channel IR Line Sensors (3.3 V modules recommended)
static constexpr bool    ENABLE_LINE_SENSORS = true;
static constexpr uint8_t PIN_IR_LEFT         = 34;
static constexpr uint8_t PIN_IR_CENTER       = 35;
static constexpr uint8_t PIN_IR_RIGHT        = 36;
static constexpr bool    IR_LINE_ACTIVE_LOW  = true;

// Optional Soft-Bumper Passive Contact Switch (active LOW, internal pullup)
static constexpr bool    ENABLE_BUMPER_SWITCH = false;
static constexpr uint8_t PIN_BUMPER_SWITCH    = 23;

// Optional Battery Voltage Divider Monitoring (e.g., 100kΩ top / 33kΩ bottom)
// Ratio = (R1 + R2) / R2 = (100 + 33) / 33 = 4.03f
static constexpr bool     ENABLE_BATTERY_MONITOR = false;
static constexpr uint8_t  PIN_VBAT_ADC           = 39; // Input-only ADC1_CH3
static constexpr float    VBAT_DIVIDER_RATIO     = 4.03f;
static constexpr float    VBAT_ADC_REF_V         = 3.30f;
static constexpr float    VBAT_WARN_V            = 6.80f; // 2S Li-Ion warning
static constexpr float    VBAT_CUTOFF_V          = 6.20f; // Safe shutdown cutoff
static constexpr uint32_t VBAT_INTERVAL_MS       = 1000;

static constexpr uint8_t  PIN_STATUS_LED         = 2;

// PWM & Motor Calibration
static constexpr uint32_t PWM_FREQ_HZ       = 20000;
static constexpr uint8_t  PWM_RESOLUTION    = 8;
static constexpr uint8_t  PWM_CH_LEFT       = 0;
static constexpr uint8_t  PWM_CH_RIGHT      = 1;
static constexpr bool     INVERT_LEFT       = false;
static constexpr bool     INVERT_RIGHT      = false;
static constexpr float    TRIM_LEFT         = 1.00f;
static constexpr float    TRIM_RIGHT        = 1.00f;
static constexpr uint8_t  MIN_EFFECTIVE_PWM = 55;

// Competition & Mode Settings (Independently Configurable)
static constexpr uint8_t  MAX_SPEED_COMPETITION = 90;
static constexpr uint8_t  MAX_SPEED_PRACTICE    = 55;
static constexpr uint8_t  DEFAULT_DRIVE_SPEED   = 65;
static constexpr float    DEFAULT_STEER_GAIN    = 0.75f; // 0.3..1.0 turning sharpness
static constexpr uint32_t MATCH_DURATION_SEC    = 120;   // 2-minute timed match

static constexpr uint8_t  LINE_BASE_SPEED_PCT   = 55;
static constexpr float    LINE_KP_STEER         = 26.0f; // Proportional steering gain

static constexpr uint8_t  OBSTACLE_SPEED_PCT    = 55;
static constexpr float    OBSTACLE_AVOID_CM     = 24.0f;

static constexpr uint8_t  BALLOON_APPROACH_PCT  = 45;
static constexpr uint8_t  BALLOON_PUSH_PCT      = 65;
static constexpr float    BALLOON_DETECT_CM     = 22.0f;
static constexpr uint32_t BALLOON_PUSH_MS       = 700;

// Safety & Logging
static constexpr uint32_t CMD_WATCHDOG_MS       = 600;
static constexpr uint32_t TELEMETRY_MS          = 200;
static constexpr uint8_t  PERF_LOG_CAPACITY     = 24;
static constexpr uint32_t SERIAL_BAUD           = 115200;

// Wi-Fi AP (no personal passwords committed)
static constexpr const char* WIFI_AP_SSID       = "2WD-Comp-Robot";
static constexpr const char* WIFI_AP_PASSWORD   = "";
static constexpr uint16_t    HTTP_PORT          = 80;
static constexpr uint16_t    WS_PORT            = 81;

#endif // CONFIG_H
