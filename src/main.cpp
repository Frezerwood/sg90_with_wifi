#include <Arduino.h>
#include "ServoManager.h" // Подключаем только заголовки
#include "WebManager.h"

// Создаем объекты
ServoManager servo(18); // Наш пин 18
WebManager web(servo);

void setup() {
    Serial.begin(115200);
    
    // Инициализация серво
    servo.begin();
    
    // Запуск сети и сервера
    // Замените на ваши данные Wi-Fi
    web.begin("Frzwd", "vekc0453");
    
    Serial.println("System ready!");
}

void loop() {
    // Здесь пусто, так как AsyncWebServer и WebSockets 
    // работают в фоновом режиме на другом ядре или по прерываниям.
}