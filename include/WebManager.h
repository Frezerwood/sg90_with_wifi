#ifndef WEB_MANAGER_H
#define WEB_MANAGER_H

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include "ServoManager.h"

class WebManager {
private:
    AsyncWebServer server;
    AsyncWebSocket ws;
    ServoManager& servo; // Ссылка на наш менеджер серво

    void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type,
                 void *arg, uint8_t *data, size_t len);

public:
    WebManager(ServoManager& s);
    void begin(const char* ssid, const char* password);
};

#endif