#include <Wire.h>
#include <MPU6050.h>
#include <ESP32Servo.h>

MPU6050 mpu;
Servo servoL;
Servo servoR;

const int PIN_SDA = 21;
const int PIN_SCL = 22;
const int PIN_SERVO_L = 18;
const int PIN_SERVO_R = 19;
const int PIN_ENC_CLK = 25;
const int PIN_ENC_DT = 26;
const int PIN_ENC_SW = 27;

// Tunable PID gains (adjustable live via rotary encoder)
float kp = 2.4f;
float ki = 0.15f;
float kd = 0.08f;
int activeGain = 0; // 0 = Kp, 1 = Ki, 2 = Kd

float angle = 0.0f;
float integral = 0.0f;
float prevError = 0.0f;
int lastClk = HIGH;
unsigned long lastBtnTime = 0;
unsigned long lastLoopUs = 0;
unsigned long lastPrintMs = 0;

const unsigned long LOOP_PERIOD_US = 10000; // 100 Hz control loop

void updateEncoder() {
  int clk = digitalRead(PIN_ENC_CLK);
  if (clk != lastClk && clk == LOW) {
    int delta = (digitalRead(PIN_ENC_DT) != clk) ? 1 : -1;
    if (activeGain == 0) {
      kp = max(0.0f, kp + delta * 0.1f);
    } else if (activeGain == 1) {
      ki = max(0.0f, ki + delta * 0.02f);
    } else {
      kd = max(0.0f, kd + delta * 0.01f);
    }
  }
  lastClk = clk;

  if (digitalRead(PIN_ENC_SW) == LOW && (millis() - lastBtnTime) > 250) {
    lastBtnTime = millis();
    activeGain = (activeGain + 1) % 3;
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_SDA, PIN_SCL);
  mpu.initialize();

  pinMode(PIN_ENC_CLK, INPUT_PULLUP);
  pinMode(PIN_ENC_DT, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);
  lastClk = digitalRead(PIN_ENC_CLK);

  servoL.attach(PIN_SERVO_L);
  servoR.attach(PIN_SERVO_R);
  servoL.write(90);
  servoR.write(90);

  lastLoopUs = micros();
}

void loop() {
  updateEncoder();

  unsigned long nowUs = micros();
  if (nowUs - lastLoopUs < LOOP_PERIOD_US) {
    return;
  }
  float dt = (nowUs - lastLoopUs) / 1000000.0f;
  lastLoopUs = nowUs;

  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Pitch angle from accelerometer (degrees) + gyro rate (deg/s)
  float accelAngle = atan2((float)ax, sqrt((float)ay * ay + (float)az * az)) * 180.0f / PI;
  float gyroRateY = gy / 131.0f;

  // Complementary filter (98% gyro short-term, 2% accel long-term)
  angle = 0.98f * (angle + gyroRateY * dt) + 0.02f * accelAngle;

  // PID around upright setpoint (0 degrees)
  float error = 0.0f - angle;
  integral = constrain(integral + error * dt, -30.0f, 30.0f);
  float derivative = (error - prevError) / dt;
  prevError = error;

  float output = (kp * error) + (ki * integral) + (kd * derivative);
  int cmdL = constrain((int)(90.0f + output), 20, 160);
  int cmdR = constrain((int)(90.0f - output), 20, 160);

  servoL.write(cmdL);
  servoR.write(cmdR);

  if (millis() - lastPrintMs >= 200) {
    lastPrintMs = millis();
    Serial.printf("Angle:%.2f Out:%.1f | Kp:%.2f Ki:%.2f Kd:%.2f (Mode:%d)\n",
                  angle, output, kp, ki, kd, activeGain);
  }
}
