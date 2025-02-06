#include <SoftwareSerial.h>

// Arduino pin 2 <-> RX (ESP TX)
// Arduino pin 3 <-> TX (ESP RX)
SoftwareSerial espSerial(2, 3);

void setup() {
  // For debugging on PC:
  Serial.begin(9600);
  // For communication with ESP:
  espSerial.begin(9600);

  Serial.println("Arduino started. Initializing...");
  delay(1000);
}

void loop() {
  
  float average_rpm = 123.4;
  float robot_speed = 5.67;
  float temperature = 22.5;
  float pressure = 1013.2;
  float battery_voltage = 3.95;
  int   time = 123456;
  float gps_latitude = 37.7749;
  float gps_longitude = -122.4194;
  float gps_altitude = 30.5;
  
  String dataToSend = String("{") +
                      "\"average_rpm\":" + average_rpm + "," +
                      "\"robot_speed\":" + robot_speed + "," +
                      "\"temperature\":" + temperature + "," +
                      "\"pressure\":" + pressure + "," +
                      "\"battery_voltage\":" + battery_voltage + "," +
                      "\"time\":" + time + "," +
                      "\"gps_latitude\":" + gps_latitude + "," +
                      "\"gps_longitude\":" + gps_longitude + "," +
                      "\"gps_altitude\":" + gps_altitude +
                      "}";

  Serial.print("Sending to ESP: ");
  Serial.println(dataToSend);
  
  espSerial.println(dataToSend); // so the ESP can use readStringUntil('\n')
  
  delay(5000);
}
