#ifndef SERVO_MANAGER_H
#define SERVO_MANAGER_H

#include <ESP32Servo.h>

class ServoManager {
private:
    Servo myServo;
    int pin;
public:
    ServoManager(int gpio_pin);
    void begin();
    void setAngle(int angle);
};

#endif