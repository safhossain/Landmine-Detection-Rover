/****************************************************************************************************************************
  ESP8266_WebSocketClient.ino
  For ESP8266

  Based on and modified from WebSockets libarary https://github.com/Links2004/arduinoWebSockets
  to support other boards such as  SAMD21, SAMD51, Adafruit's nRF52 boards, etc.

  Built by Khoi Hoang https://github.com/khoih-prog/WebSockets_Generic
  Licensed under MIT license

  Originally Created on: 24.05.2015
  Original Author: Markus Sattler

  Modification by: Safwan Hossain (12.02.2025)
  This firmware acts as a WebSocket client that receives messages from a WebSocket server.
  Upon receiving a text message, it immediately re-sends the data via an HTTP POST request
  to an HTTP-based server (defined by HTTP_SERVER_URL in config.h). This allows us to verify
  message reception without using the serial monitor.
*****************************************************************************************************************************/

#if !defined(ESP8266)
  #error This code is intended to run only on the ESP8266 boards! Please check your Tools->Board setting.
#endif

#include "config.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WebSocketsClient_Generic.h>

WiFiClient wifiClient;
WebSocketsClient webSocket;

#define USE_SSL false

void sendHTTPPost(const char* payload);

bool alreadyConnected = false;

void webSocketEvent(const WStype_t & type, uint8_t * payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED:
      if (!alreadyConnected) {
        alreadyConnected = true;      
        sendHTTPPost("{\"message\":\"Connected\"}");
        webSocket.sendTXT("Connected");
      }
      break;
      
    case WStype_TEXT:
      // Received a text message from the server.
      // Sockets work with raw bytes (that's why it's uint8_t *). Gotta cast to String
      sendHTTPPost((char*)payload);
      break;
      
    case WStype_DISCONNECTED:
      if (alreadyConnected) {
        sendHTTPPost("{\"message\":\"Disconnected from WebSocket server\"}");
        alreadyConnected = false;
      }
      break;
      
    case WStype_BIN:{
      char binMsg[128];
      snprintf(binMsg, sizeof(binMsg), "Binary message received. Length: %u", (unsigned int)length);
      sendHTTPPost(binMsg);
      }
      break;
      
    case WStype_PING:
      // pong will be send automatically
      Serial.printf("[WSc] get ping\n");
      break;

    case WStype_PONG:
      // answer to a ping we send
      Serial.printf("[WSc] get pong\n");
      break;

    case WStype_ERROR:{      
      sendHTTPPost("WebSocket error encountered");
      Serial.println("[WSc] Error encountered");
      break;
    }
    case WStype_FRAGMENT_TEXT_START:
    case WStype_FRAGMENT_BIN_START:
    case WStype_FRAGMENT:
    case WStype_FRAGMENT_FIN:
      break;

    default:
      break;
  }
}

void sendHTTPPost(const char* payload) {
  HTTPClient http;  
  http.begin(wifiClient, HTTP_SERVER_URL);
  http.addHeader("Content-Type", "application/json");  
  int httpCode = http.POST(payload);
  http.end();
}

void setup() {  
  Serial.begin(115200);
  delay(200);  
 
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }  
  
#if USE_SSL
  webSocket.beginSSL(WS_SERVER, WS_PORT);
#else
  webSocket.begin(WS_SERVER, WS_PORT, "/");
#endif
  webSocket.onEvent(webSocketEvent);
  webSocket.setReconnectInterval(5000);
}

void loop() {
  webSocket.loop();  
}

