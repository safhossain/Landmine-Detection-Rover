#include "config.h"

#include <Hash.h>
#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <WebSocketsClient_Generic.h>


#define SEND_INTERVAL 1000

ESP8266WiFiMulti WiFiMulti;
WebSocketsClient webSocket;

/* change RANDOM_DATA_MODE to false if reading from serial */
#define RANDOM_DATA_MODE true
#define Teensy Serial

#define WS_SERVER SERVER_IP
#define WS_PORT SERVER_PORT

bool alreadyConnected = false;


void sendTXTMessage() {
  String output;
  if (RANDOM_DATA_MODE) {
    static uint64_t sendTXTMessage_timeout = 0;
    uint64_t now = millis();
    if (now > sendTXTMessage_timeout) {
      output = generateRandomData();
      webSocket.sendTXT(output);
      sendTXTMessage_timeout = millis() + SEND_INTERVAL;
    }
  } else {
    output = readFromSerial();
    if (output != "") {
      webSocket.sendTXT(output);
    }
  }
}

void webSocketEvent(const WStype_t& type, uint8_t* payload, const size_t& length) {
  //   Serial.print("WebSockets Client started @ IP address: ");
  //   Serial.println(WiFi.localIP());
  switch (type) {
    case WStype_DISCONNECTED:
      if (alreadyConnected) {
        Serial.println("[WSc] Disconnected!");
        alreadyConnected = false;
      }
      break;

    case WStype_CONNECTED:
        alreadyConnected = true;
        Serial.print("[WSc] Connected to url: ");
        Serial.println((char*)payload);
        // send message to server when Connected
        // i want it to identify itself when it does so smth like {status:connected, id:rover_driving_module}
        // i have its own ip here but thats useless for now
        webSocket.sendTXT("{\"status\":\"Connected\", \"IP\":\"" + WiFi.localIP().toString() + "\"}");
      break;

    case WStype_TEXT:
      // this will be a json file that will be parsed
      Serial.printf("[WSc] get text: %s\n", payload);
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

void setup() {
  Serial.begin(115200);

  WiFiMulti.addAP(WIFI_SSID, WIFI_PASSWORD);

  while (WiFiMulti.run() != WL_CONNECTED) {
    Serial.print(".");
    delay(100);
  }

  Serial.println();
  // Client address
  Serial.print("WebSockets Client started @ IP address: ");
  Serial.println(WiFi.localIP());

  // server address, port and URL
  Serial.print("Connecting to WebSockets Server @ ");


  webSocket.begin(WS_SERVER, WS_PORT, "/");
  webSocket.onEvent(webSocketEvent);

  // try ever 5000 again if connection has failed
  webSocket.setReconnectInterval(5000);

  // start heartbeat (optional)
  // ping server every 15000 ms
  // expect pong from server within 3000 ms
  // consider connection disconnected if pong is not received 2 times
  webSocket.enableHeartbeat(15000, 3000, 2);
}

void loop() {
  webSocket.loop();
  sendTXTMessage();
}

String generateRandomData() {
  int front_right_motor_rpm = random(1000, 3000);
  int front_left_motor_rpm = random(1000, 3000);
  int back_right_motor_rpm = random(1000, 3000);
  int back_left_motor_rpm = random(1000, 3000);
  int average_rpm = random(1000, 3000);
  float robot_speed = random(0, 100) + random(0, 100) / 100.0;
  float temperature = random(-10, 40);
  float pressure = random(900, 1100);
  float batteryVoltage = random(30, 60) / 10.0;
  int timeValue = random(1000, 99999);
  float gps_latitude = random(-900, 900) / 10.0;
  float gps_longitude = random(-1800, 1800) / 10.0;
  float gps_altitude = random(0, 5000) / 10.0;

  return "[" + String(front_right_motor_rpm) + ", " + String(front_left_motor_rpm) + ", " + String(back_right_motor_rpm) + ", " + String(back_left_motor_rpm) + ", " + String(average_rpm) + ", " + String(robot_speed, 2) + ", " + String(temperature, 1) + ", " + String(pressure, 1) + ", " + String(batteryVoltage, 1) + ", " + String(timeValue) + ", " + String(gps_latitude, 6) + ", " + String(gps_longitude, 6) + ", " + String(gps_altitude, 1) + "]";
}

String readFromSerial() {
  char incomingByte;
  String jsonMessage;
  while (Teensy.available()) {
    incomingByte = Teensy.read();
    jsonMessage += incomingByte;
    delay(2);
  }
  return jsonMessage;
}