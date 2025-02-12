/****************************************************************************************************************************
  ESP8266_WebSocketClient.ino
  For ESP8266

  Based on and modified from WebSockets libarary https://github.com/Links2004/arduinoWebSockets
  to support other boards such as  SAMD21, SAMD51, Adafruit's nRF52 boards, etc.

  Built by Khoi Hoang https://github.com/khoih-prog/WebSockets_Generic
  Licensed under MIT license

  Originally Created on: 24.05.2015
  Original Author: Markus Sattler

  Modification by: Safwan Hossain (10.02.2025)
*****************************************************************************************************************************/

#if !defined(ESP8266)
  #error This code is intended to run only on the ESP8266 boards ! Please check your Tools->Board setting.
#endif

#define _WEBSOCKETS_LOGLEVEL_     2

#include "config.h"

#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>

#include <ArduinoJson.h>

#include <WebSocketsClient_Generic.h>

#include <Hash.h>

ESP8266WiFiMulti WiFiMulti;
WebSocketsClient webSocket;

#define USE_SSL           false

/* change RANDOM_DATA_MODE to false if reading from serial */
#define RANDOM_DATA_MODE  true
 
#define Teensy Serial

#if USE_SSL
  // Deprecated echo.websocket.org to be replaced
  #define WS_SERVER           "wss://echo.websocket.org"
  #define WS_PORT             443
#else
  // To run a local WebSocket Server
  #define WS_SERVER           SERVER_IP
  #define WS_PORT             SERVER_PORT
#endif

bool alreadyConnected = false;

String messageToSend = "From " ARDUINO_BOARD;

void sendTXTMessage(){
  static uint64_t sendTXTMessage_timeout = 0;
  uint64_t now = millis();

#define SEND_INTERVAL         1000L

  // sendTXTMessage every SEND_INTERVAL seconds
  if (now > sendTXTMessage_timeout){

    String output;
#if RANDOM_DATA_MODE
    output = generateRandomData();
    Serial.print("Generated payload: ");
    Serial.print(output);
#else
    output = readFromSerial();
#endif

    Serial.print("Sending payload: ");
    Serial.println(output);
    // Send event
    webSocket.sendTXT(output);
    // Print JSON for debugging
    Serial.println(output);
    sendTXTMessage_timeout = millis() + SEND_INTERVAL;
  }
}

void webSocketEvent(const WStype_t& type, uint8_t * payload, const size_t& length){
  switch (type){
    case WStype_DISCONNECTED:
      if (alreadyConnected){
        Serial.println("[WSc] Disconnected!");
        alreadyConnected = false;
      }

      break;

    case WStype_CONNECTED:{
      alreadyConnected = true;

      Serial.print("[WSc] Connected to url: ");
      Serial.println((char *) payload);

      // send message to server when Connected
      webSocket.sendTXT("Connected");
    }
    break;

    case WStype_TEXT:
      Serial.printf("[WSc] get text: %s\n", payload);
      // send message to server
      //sendTXTMessage();
      break;

    case WStype_BIN:
      Serial.printf("[WSc] get binary length: %u\n", length);
      hexdump(payload, length);
      // send data to server
      webSocket.sendBIN(payload, length);
      break;

    case WStype_PING:
      // pong will be send automatically
      Serial.printf("[WSc] get ping\n");
      break;

    case WStype_PONG:
      // answer to a ping we send
      Serial.printf("[WSc] get pong\n");
      break;

    case WStype_ERROR:
    case WStype_FRAGMENT_TEXT_START:
    case WStype_FRAGMENT_BIN_START:
    case WStype_FRAGMENT:
    case WStype_FRAGMENT_FIN:
      break;

    default:
      break;
  }
}

void setup(){  
  Serial.begin(115200);
  while (!Serial);
  delay(200);
  Serial.print("\nStart ESP8266_WebSocketClient on ");
  Serial.println(ARDUINO_BOARD);
  Serial.println(WEBSOCKETS_GENERIC_VERSION);
  //Serial.setDebugOutput(true);
  WiFiMulti.addAP(WIFI_SSID, WIFI_PASSWORD);
  //WiFi.disconnect();
  while (WiFiMulti.run() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(100);
  }
  Serial.println();
  // Client address
  Serial.print("WebSockets Client started @ IP address: ");
  Serial.println(WiFi.localIP());
  // server address, port and URL
  Serial.print("Connecting to WebSockets Server @ ");
  Serial.println(WS_SERVER);
  // server address, port and URL
#if USE_SSL
  webSocket.beginSSL(WS_SERVER, WS_PORT);
#else
  webSocket.begin(WS_SERVER, WS_PORT, "/");
#endif  
  webSocket.onEvent(webSocketEvent);  

  // try ever 5000 again if connection has failed
  webSocket.setReconnectInterval(5000);

  // start heartbeat (optional)
  // ping server every 15000 ms
  // expect pong from server within 3000 ms
  // consider connection disconnected if pong is not received 2 times
  webSocket.enableHeartbeat(15000, 3000, 2);

  // server address, port and URL
  Serial.print("Connected to WebSockets Server @ IP address: ");
  Serial.println(WS_SERVER);
}

void loop(){
  webSocket.loop();
  sendTXTMessage();
}

String generateRandomData() {
  int     front_right_motor_rpm = random(1000, 3000);
  int     front_left_motor_rpm  = random(1000, 3000);
  int     back_right_motor_rpm  = random(1000, 3000);
  int     back_left_motor_rpm   = random(1000, 3000);
  int     average_rpm           = random(1000, 3000);
  float   robot_speed           = random(0, 100) + random(0, 100)/100.0; 
  float   temperature           = random(-10, 40);
  float   pressure              = random(900, 1100);
  float   batteryVoltage        = random(30, 60) / 10.0; 
  int     timeValue             = random(1000, 99999);
  float   gps_latitude          = random(-900, 900) / 10.0;
  float   gps_longitude         = random(-1800, 1800) / 10.0;
  float   gps_altitude          = random(0, 5000) / 10.0;
    
    return "[" +
           String(front_right_motor_rpm)    + ", " +
           String(front_left_motor_rpm)     + ", " +
           String(back_right_motor_rpm)     + ", " +
           String(back_left_motor_rpm)      + ", " +
           String(average_rpm)              + ", " +
           String(robot_speed, 2)           + ", " +
           String(temperature, 1)           + ", " +
           String(pressure, 1)              + ", " +
           String(batteryVoltage, 1)        + ", " +
           String(timeValue)                + ", " +
           String(gps_latitude, 6)          + ", " +
           String(gps_longitude, 6)         + ", " +
           String(gps_altitude, 1)          + "]";
}

String readFromSerial(){
  char incomingByte;
  String jsonMessage;
  while(Teensy.available()){
    incomingByte = Teensy.read();
    jsonMessage += incomingByte;
    delay(2);
  }
  return jsonMessage;
}

