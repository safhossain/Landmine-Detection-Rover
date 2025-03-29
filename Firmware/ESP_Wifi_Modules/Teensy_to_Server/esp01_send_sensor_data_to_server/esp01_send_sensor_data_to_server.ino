#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include "config.h"
#define Teensy Serial

/* comment or uncomment based on mode to work with: */
// #define RANDOM_DATA_MODE

const char* SSID        = WIFI_SSID;
const char* PASSWORD    = WIFI_PASSWORD;
const char* SERVER_URL  = SERVER_IP;

WiFiClient wifiClient;

unsigned long interval = 1000; //in ms
unsigned long lastSendTime = 0;

void setup() {
  Serial.begin(115200);
  delay(100);
  
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to ");
  Serial.print(SSID);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print("Connecting to (");
    Serial.print(SSID);
    Serial.print(", ");
    Serial.print(PASSWORD);
    Serial.print(")");
    Serial.print("...\n");
  }
  
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {  
  sendData();
}

void sendData() {
    String payload;

#ifdef RANDOM_DATA_MODE
      payload = generateRandomData();
      Serial.print("Generated payload: ");
      Serial.println(payload);
      delay(1000);
#else
      payload = readFromSerial();      
#endif
    if(payload == ""){
      return;
    }    
    
    HTTPClient http;
    http.begin(wifiClient, SERVER_URL);
    http.addHeader("Content-Type", "application/json");

    int httpCode = http.POST(payload);

    if (httpCode > 0) {  // suck-cess
      Serial.print("[HTTP] Response code: ");
      Serial.println(httpCode);
      String response = http.getString();
      Serial.print("[HTTP] Server response: ");
      Serial.println(response);
    } else { // error dumb ass
      Serial.print("[HTTP] Error on sending POST: ");
      Serial.println(http.errorToString(httpCode));
    }
    http.end();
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
           String(front_left_motor_rpm)    + ", " +
           String(back_right_motor_rpm)    + ", " +
           String(back_left_motor_rpm)    + ", " +
           String(average_rpm)    + ", " +
           String(robot_speed, 2) + ", " +
           String(temperature, 1) + ", " +
           String(pressure, 1)    + ", " +
           String(batteryVoltage, 1) + ", " +
           String(timeValue)      + ", " +
           String(gps_latitude, 6)  + ", " +
           String(gps_longitude, 6) + ", " +
           String(gps_altitude, 1)  + "]";
}