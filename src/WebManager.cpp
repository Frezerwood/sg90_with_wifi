#include "WebManager.h"

WebManager::WebManager(ServoManager& s) : server(80), ws("/ws"), servo(s) {}

void WebManager::onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type,
                         void *arg, uint8_t *data, size_t len) {
    if (type == WS_EVT_DATA) {
        data[len] = '\0';
        int angle = atoi((char*)data); // Получаем угол из WebSocket
        servo.setAngle(angle);
    }
}

void WebManager::begin(const char* ssid, const char* password) {
    if(!LittleFS.begin()){ Serial.println("LittleFS Error"); return; }

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(500);
    Serial.println(WiFi.localIP());

    ws.onEvent([this](AsyncWebSocket *s, AsyncWebSocketClient *c, AwsEventType t, void *a, uint8_t *d, size_t l) {
        this->onEvent(s, c, t, a, d, l);
    });
    server.addHandler(&ws);

    // Раздаем индексную страницу
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/index.html", "text/html");
    });

    server.begin();
}