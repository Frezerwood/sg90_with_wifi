#include "ServoManager.h"

ServoManager::ServoManager(int gpio_pin) : pin(gpio_pin) {}

void ServoManager::begin() {
    myServo.attach(pin, 500, 2400); // Стандартные мин/макс импульсы
}

void ServoManager::setAngle(int angle) {
    if (angle >= 0 && angle <= 180) {
        myServo.write(angle);
    }
}