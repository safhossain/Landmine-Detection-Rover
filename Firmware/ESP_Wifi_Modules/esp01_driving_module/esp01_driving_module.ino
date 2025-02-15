#include "config.h"

#include <Hash.h>
#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <WebSocketsClient_Generic.h>


ESP8266WiFiMulti WiFiMulti;
WebSocketsClient webSocket;

#define WS_SERVER SERVER_IP
#define WS_PORT SERVER_PORT

// Motor control pin definitions
#define FRONT_RIGHT_PINS_FWRD 12
#define FRONT_RIGHT_PINS_BWRD 13
#define FRONT_LEFT_PINS_FWRD 16
#define FRONT_LEFT_PINS_BWRD 14
#define BACK_LEFT_PINS_FWRD 1
#define BACK_LEFT_PINS_BWRD 3
#define BACK_RIGHT_PINS_FWRD 4
#define BACK_RIGHT_PINS_BWRD 5


// Array of motor pins
const int motorPins[][2] = {
    {FRONT_RIGHT_PINS_FWRD, FRONT_RIGHT_PINS_BWRD},
    {FRONT_LEFT_PINS_FWRD, FRONT_LEFT_PINS_BWRD},
    {BACK_LEFT_PINS_FWRD, BACK_LEFT_PINS_BWRD},
    {BACK_RIGHT_PINS_FWRD, BACK_RIGHT_PINS_BWRD}};

bool alreadyConnected = false;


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
      // Serial.printf("[WSc] get text: %s\n", payload);
      processJsonPayload(payload, length);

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
    // Set all motor pins as outputs
    for (int i = 0; i < 4; i++) {
        pinMode(motorPins[i][0], OUTPUT);
        pinMode(motorPins[i][1], OUTPUT);
    }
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
}



void processJsonPayload(uint8_t* payload, size_t length) {
    // Create a character buffer to hold the JSON string
    char jsonString[length + 1];  // +1 for null terminator
    memcpy(jsonString, payload, length);
    jsonString[length] = '\0'; // Ensure it's null-terminated

    // Allocate memory for JSON parsing
    StaticJsonDocument<512> doc;

    // Parse JSON
    DeserializationError error = deserializeJson(doc, jsonString);

    // Check if parsing was successful
    if (error) {
        Serial.print("JSON parsing failed: ");
        Serial.println(error.c_str());
        return;
    }

    // Extract values
    int fr_speed = doc["front_right_motor"]["speed"];
    int fr_direction = doc["front_right_motor"]["direction"];
    int fl_speed = doc["front_left_motor"]["speed"];
    int fl_direction = doc["front_left_motor"]["direction"];
    int br_speed = doc["back_right_motor"]["speed"];
    int br_direction = doc["back_right_motor"]["direction"];
    int bl_speed = doc["back_left_motor"]["speed"];
    int bl_direction = doc["back_left_motor"]["direction"];

    analogWrite(FRONT_RIGHT_PINS_FWRD, fr_speed*(fr_direction));
    analogWrite(FRONT_RIGHT_PINS_BWRD, fr_speed*(!fr_direction));
    analogWrite(FRONT_LEFT_PINS_FWRD,  fl_speed*(fl_direction));
    analogWrite(FRONT_LEFT_PINS_BWRD, fl_speed*(!fl_direction));
    analogWrite(BACK_LEFT_PINS_FWRD,br_speed*(br_direction));
    analogWrite(BACK_LEFT_PINS_BWRD,br_speed*(!br_direction));
    analogWrite(BACK_RIGHT_PINS_FWRD,bl_speed*(bl_direction));
    analogWrite(BACK_RIGHT_PINS_BWRD,bl_speed*(!bl_direction));

    // Print values to Serial Monitor
    // Serial.println("Motor Speeds and Directions:");
    // Serial.print("Front Right: Speed = "); Serial.print(fr_speed);
    // Serial.print(", Direction = "); Serial.println(fr_direction);
    
    // Serial.print("Front Left: Speed = "); Serial.print(fl_speed);
    // Serial.print(", Direction = "); Serial.println(fl_direction);

    // Serial.print("Back Right: Speed = "); Serial.print(br_speed);
    // Serial.print(", Direction = "); Serial.println(br_direction);

    // Serial.print("Back Left: Speed = "); Serial.print(bl_speed);
    // Serial.print(", Direction = "); Serial.println(bl_direction);
}