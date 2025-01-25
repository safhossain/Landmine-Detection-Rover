#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

#define Teensy Serial

const char* SSID       = "talhaDumbass";
const char* PASSWORD   = "safwan12";
const char* SERVER_URL = "http://192.168.194.51:3002/data";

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
    Serial.print(".");
  }
  
  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {  
  sendData();
}

void sendData() {
  unsigned long currentMillis = millis();
  
  if (currentMillis - lastSendTime >= interval) {
    lastSendTime = currentMillis;
    
    int    average_rpm    = random(1000, 3000);
    float  robot_speed    = random(0, 100) + random(0, 100)/100.0; 
    float  temperature    = random(-10, 40);
    float  pressure       = random(900, 1100);
    float  batteryVoltage = random(30, 60) / 10.0; 
    int    timeValue      = random(1000, 99999);
    float  gps_latitude   = random(-900, 900) / 10.0;  
    float  gps_longitude  = random(-1800, 1800) / 10.0;
    float  gps_altitude   = random(0, 5000) / 10.0;    
    
    // Format: [average_rpm, robot_speed, temperature, pressure, battery_voltage, time, gps_latitude, gps_longitude, gps_altitude ]

    // String payload = "[" +
    //                  String(average_rpm)       + ", " +
    //                  String(robot_speed)       + ", " +
    //                  String(temperature)       + ", " +
    //                  String(pressure)          + ", " +
    //                  String(batteryVoltage)    + ", " +
    //                  String(timeValue)         + ", " +
    //                  String(gps_latitude)      + ", " +
    //                  String(gps_longitude)     + ", " +
    //                  String(gps_altitude)      + "]";
    String payload = readFromSerial();
    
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

