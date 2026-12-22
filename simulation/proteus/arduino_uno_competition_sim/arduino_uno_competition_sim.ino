/*
 * Proteus-Compatible Arduino Uno Competition Mode Simulator
 * Project: 2WD-Competition-Robot-Car (Stage A: Mode Logic & Sensors)
 *
 * Select mode via Virtual Terminal (9600 baud):
 *   1 = Manual Stop   2 = Line Follow (A0-A2)   3 = Obstacle Course
 *   4 = Soft-Bumper Balloon Challenge (D4 switch / ultrasonic)
 *   E = E-STOP        X = Reset
 */

const uint8_t PIN_ENA = 5, PIN_IN1 = 7, PIN_IN2 = 8;
const uint8_t PIN_ENB = 6, PIN_IN3 = 9, PIN_IN4 = 10;
const uint8_t PIN_TRIG = 3, PIN_ECHO = 2;
const uint8_t PIN_BUMPER = 4;
const uint8_t PIN_IR_L = A0, PIN_IR_C = A1, PIN_IR_R = A2;

uint8_t mode = 1; // 1=STOP, 2=LINE, 3=OBSTACLE, 4=BALLOON, 9=ESTOP

void motor(uint8_t i1, uint8_t i2, uint8_t en, int pwm) {
    if (pwm == 0) { digitalWrite(i1, LOW); digitalWrite(i2, LOW); analogWrite(en, 0); }
    else if (pwm > 0) { digitalWrite(i1, HIGH); digitalWrite(i2, LOW); analogWrite(en, constrain(pwm, 0, 255)); }
    else { digitalWrite(i1, LOW); digitalWrite(i2, HIGH); analogWrite(en, constrain(-pwm, 0, 255)); }
}
void stopAll() { motor(PIN_IN1, PIN_IN2, PIN_ENA, 0); motor(PIN_IN3, PIN_IN4, PIN_ENB, 0); }

void setup() {
    pinMode(PIN_ENA, OUTPUT); pinMode(PIN_IN1, OUTPUT); pinMode(PIN_IN2, OUTPUT);
    pinMode(PIN_ENB, OUTPUT); pinMode(PIN_IN3, OUTPUT); pinMode(PIN_IN4, OUTPUT);
    pinMode(PIN_TRIG, OUTPUT); pinMode(PIN_ECHO, INPUT);
    pinMode(PIN_BUMPER, INPUT_PULLUP);
    pinMode(PIN_IR_L, INPUT); pinMode(PIN_IR_C, INPUT); pinMode(PIN_IR_R, INPUT);
    stopAll();
    Serial.begin(9600);
    Serial.println(F("Competition Sim Ready [1/2/3/4/E/X]"));
}

void loop() {
    if (Serial.available()) {
        char c = toupper(Serial.read());
        if (c == 'E') { mode = 9; stopAll(); Serial.println(F("ESTOP")); }
        else if (c == 'X') { mode = 1; stopAll(); Serial.println(F("RESET->STOP")); }
        else if (mode != 9 && c >= '1' && c <= '4') { mode = c - '0'; stopAll(); Serial.print(F("MODE=")); Serial.println(mode); }
    }
    if (mode == 1 || mode == 9) { stopAll(); return; }
    if (mode == 2) {
        int l = digitalRead(PIN_IR_L) == LOW ? 1 : 0;
        int c = digitalRead(PIN_IR_C) == LOW ? 1 : 0;
        int r = digitalRead(PIN_IR_R) == LOW ? 1 : 0;
        int sum = l + c + r;
        if (sum == 0) { stopAll(); return; }
        float err = (float)(r - l) / (float)sum;
        motor(PIN_IN1, PIN_IN2, PIN_ENA, (int)(145 + err * 65));
        motor(PIN_IN3, PIN_IN4, PIN_ENB, (int)(145 - err * 65));
    } else if (mode == 3) {
        digitalWrite(PIN_TRIG, LOW); delayMicroseconds(2);
        digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
        digitalWrite(PIN_TRIG, LOW);
        unsigned long dur = pulseIn(PIN_ECHO, HIGH, 25000UL);
        float cm = dur > 0 ? dur * 0.0343 * 0.5 : -1.0;
        if (cm < 0) stopAll();
        else if (cm < 24.0) { motor(PIN_IN1, PIN_IN2, PIN_ENA, -130); motor(PIN_IN3, PIN_IN4, PIN_ENB, 130); }
        else { motor(PIN_IN1, PIN_IN2, PIN_ENA, 150); motor(PIN_IN3, PIN_IN4, PIN_ENB, 150); }
    } else if (mode == 4) {
        if (digitalRead(PIN_BUMPER) == LOW) {
            Serial.println(F("SOFT BUMPER CONTACT"));
            motor(PIN_IN1, PIN_IN2, PIN_ENA, 180); motor(PIN_IN3, PIN_IN4, PIN_ENB, 180);
            delay(300); stopAll(); mode = 1;
        } else {
            motor(PIN_IN1, PIN_IN2, PIN_ENA, 120); motor(PIN_IN3, PIN_IN4, PIN_ENB, 120);
        }
    }
    delay(60);
}
