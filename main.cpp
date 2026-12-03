#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

const int servos = 12;

#define SERVOMIN  110 
#define SERVOMAX  500 
#define SERVO_FREQ 50

void setup() {
  Serial.begin(11500)
  Wire.begin(SDA, SCL)

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ);
  delay(10);
}

void setServoAngle(uint8_t channel, int angle) {
  if (channel >= NUM_SERVOS) return;
  angle = constrain(angle, 0, 180);
  int pulse = map(angle, 0, 180, SERVOMIN, SERVOMAX);
  pwm.setPWM(channel, 0, pulse);
}

void centerServos(int setAngle) {
  for (int i = 0; i < NUM_SERVOS; i++) {
    setServoAngle(i, setAngle);
  }
}

void swerve(uint8_t channel, unsigned long time) {
  unsigned long startTime = millis();

  while (millis() - startTime < time) {
    for (int angle = 0; angle <= 180; angle++) {
      if (millis() - startTime >= time) break;  
      servos[channel].write(angle);
      delay(15);
    }
    if (millis() - startTime >= time) break;
    delay(250);

    for (int angle = 180; angle >= 0; angle--) {
      if (millis() - startTime >= time) break; 
      servos[channel].write(angle);
      delay(15);
    }
    if (millis() - startTime >= time) break;
    delay(250);
  }
}

void wave() {
  setServoAngle(6, 180);
  setServoAngle(10, 180);
  setServoAngle(8, 180);
  swerve(2, 2000);

  centerServos(90)
}

void loop() {
  wave()
}
