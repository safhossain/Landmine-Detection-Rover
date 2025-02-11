#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <WebSocketsClient.h>
#include "config.h"
#define Teensy Serial

ESP8266WiFiMulti WiFiMulti;

const char* SSID = WIFI_SSID;
const char* PASSWORD = WIFI_PASSWORD;
const char* WEBSOCKET_SERVER_HOST = "192.168.116.51";
const uint16_t WEBSOCKET_SERVER_PORT = 3002;
const char* websocket_url = "/";

/* comment or uncomment based on mode to work with: */
#define RANDOM_DATA_MODE
//#define SERIAL_MODE 

WebSocketsClient webSocket;

String generateRandomData() {
    int     front_right_motor_rpm = random(1000, 3000);
    int     front_left_motor_rpm = random(1000, 3000);
    int     back_right_motor_rpm = random(1000, 3000);
    int     back_left_motor_rpm = random(1000, 3000);    
    int     average_rpm    = random(1000, 3000);
    float   robot_speed    = random(0, 100) + random(0, 100)/100.0; 
    float   temperature    = random(-10, 40);
    float   pressure       = random(900, 1100);
    float   batteryVoltage = random(30, 60) / 10.0; 
    int     timeValue      = random(1000, 99999);
    float   gps_latitude   = random(-900, 900) / 10.0;  
    float   gps_longitude  = random(-1800, 1800) / 10.0;
    float   gps_altitude   = random(0, 5000) / 10.0;    
    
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

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  String message;
  switch(type) {
    case WStype_CONNECTED:
      Serial.println("webSocket connected to this bitchass.");
#ifdef RANDOM_DATA_MODE
      message = generateRandomData();
      Serial.print("Sending message: ");
      Serial.println(message);
#else
      message = readFromSerial();
#endif
      webSocket.sendTXT(message);        
      break;

    case WStype_DISCONNECTED:
      Serial.println("webSocket disconnected. bye bitch");
      break;
    case WStype_TEXT:
      Serial.print("left a voice-mail: ");      
#ifdef RANDOM_DATA_MODE
      message = generateRandomData();
      Serial.print("Sending message: ");
      Serial.println(message);
#else
      message = readFromSerial();
#endif
      webSocket.sendTXT(message);
      break;

    case WStype_ERROR:
      Serial.print("dumbahh error: ");
      Serial.println((char*)payload);
      break;

    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);
  
  // wifi con-neck-shun
  WiFi.begin(SSID, PASSWORD);
  Serial.print("yo phone linging! ... ");
  Serial.print(SSID);  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }  
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  
  // websocket con-neck-shun
  webSocket.begin(WEBSOCKET_SERVER_HOST, WEBSOCKET_SERVER_PORT, websocket_url);
  webSocket.onEvent(webSocketEvent);
  webSocket.setReconnectInterval(5000); //try every 5s to reconnect if no connection
}

void loop() {
  webSocket.loop(); //stayin alive
  
  // String payload;

  // if (webSocket.isConnected()) {  // only send if connected    
  // #ifdef RANDOM_DATA_MODE
  //   payload = generateRandomData();
  //   Serial.print("Sending payload: ");
  //   Serial.println(payload);
  // #else
  //   payload = readFromSerial();
  // #endif
  //   webSocket.sendTXT(payload);
  // }

  //webSocket.sendTXT(payload);

  delay(1000);
}
