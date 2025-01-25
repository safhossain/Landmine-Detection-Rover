#include <ESP8266WiFi.h>
#include <WebSocketsClient.h>

const char* ssid = "talhaDumbass";
const char* password = "safwan12";
const char* websocket_server_host = "192.168.194.51";
const uint16_t websocket_server_port = 3002;
const char* websocket_path = "/ws";

WebSocketsClient webSocket;

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_CONNECTED:
      Serial.println("WebSocket connected");
      break;
    case WStype_DISCONNECTED:
      Serial.println("WebSocket disconnected");
      break;
    case WStype_TEXT:
      Serial.printf("Received: %s\n", payload);
      break;
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");

  webSocket.begin(websocket_server_host, websocket_server_port, websocket_path);
  webSocket.onEvent(webSocketEvent);
}

void loop() {
  webSocket.loop();  
  static unsigned long lastSend = 0;
  if (millis() - lastSend > 1000) { //1ms
    lastSend = millis();    
    String payload = "[1500, 2.34, 27.0, 1012, 3.9, 13000, 45.2, -80.7, 150.3]";
    webSocket.sendTXT(payload);
  }
}