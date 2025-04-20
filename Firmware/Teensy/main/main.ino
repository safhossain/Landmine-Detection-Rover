#include "Adafruit_BMP3XX.h"
#include <Adafruit_INA219.h>
#include <Adafruit_GPS.h>
#include "real_time_clock_abstraction.h"  // Your RTC abstraction header

// I2C sensor addresses
#define BMP_388_ADDRESS 0x77
#define INA_219_ADDRESS 0x40

// Serial connections
#define GPSSerial Serial1
#define ESP_WIFI_SEND_MODULE Serial2
#define PICO_RPM_READ_MODULE Serial2

// GPIO pins
#define CLOCK_TO_PICO 4
#define PICO_INTERRYPT_REQUEST 5

Adafruit_BMP3XX bmp;
Adafruit_INA219 ina219(INA_219_ADDRESS);
Adafruit_GPS GPS(&GPSSerial);

uint32_t timer = millis();
bool led_status = true;

bool system_clock = true;
String RPM_data = "";
String session_time_stamp;

// Coil sensor data
#define NUM_COIL_READINGS 10
long int coilReadings[NUM_COIL_READINGS];
int coilIndex = 0;

void recieve_rpm_data() {
  RPM_data = "";
  if (PICO_RPM_READ_MODULE.available()) {
    RPM_data = PICO_RPM_READ_MODULE.readStringUntil('|');
  }
}

void setup() {
  Serial.begin(9600);
  ESP_WIFI_SEND_MODULE.begin(115200);
  PICO_RPM_READ_MODULE.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(CLOCK_TO_PICO, OUTPUT);

  bmp_388_setup();
  ina_219_setup();
  setup_rtc();
  gps_setup();

  attachInterrupt(digitalPinToInterrupt(PICO_INTERRYPT_REQUEST), recieve_rpm_data, CHANGE);
  delay(2000);
  session_time_stamp = getSessionTimeStamp();
}

void loop() {
  gps_read();
  if (millis() - timer > 1000) {
    timer = millis();
    test();
    digitalWrite(LED_BUILTIN, led_status);
    led_status = !led_status;
  }
}

void bmp_388_setup() {
  if (!bmp.begin_I2C(BMP_388_ADDRESS)) {
    Serial.println("Could not find BMP388 sensor!");
    while (1);
  }
  bmp.setTemperatureOversampling(BMP3_OVERSAMPLING_8X);
  bmp.setPressureOversampling(BMP3_OVERSAMPLING_4X);
  bmp.setIIRFilterCoeff(BMP3_IIR_FILTER_COEFF_3);
  bmp.setOutputDataRate(BMP3_ODR_50_HZ);
}

void ina_219_setup() {
  if (!ina219.begin()) {
    Serial.println("Could not find INA219 sensor!");
    while (1);
  }
  ina219.setCalibration_16V_400mA();
}

void gps_setup() {
  GPS.begin(9600);
  GPS.sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA);
  GPS.sendCommand(PMTK_SET_NMEA_UPDATE_1HZ);
  delay(1000);
}

void gps_read() {
  GPS.read();
  GPS.newNMEAreceived();
  GPS.parse(GPS.lastNMEA());
}

void generate_clock() {
  digitalWrite(CLOCK_TO_PICO, system_clock ? HIGH : LOW);
  system_clock = !system_clock;
}

long int read_coil_sensor() {
  // Send a short pulse to the coil
  pinMode(10, OUTPUT);
  digitalWrite(10, LOW);
  delayMicroseconds(5);
  digitalWrite(10, HIGH);
  delayMicroseconds(10);
  digitalWrite(10, LOW);
  pinMode(10, INPUT); // Float after pulse

  // Listen on the probe pin for pulse decay
  pinMode(8, INPUT);
  unsigned long startTime = micros();

  // Wait for the probe pin to go HIGH
  while (digitalRead(8) == LOW) {
    if (micros() - startTime > 1000) return 0;  // timeout
  }
  unsigned long pulseStart = micros();

  // Wait for it to go LOW again
  while (digitalRead(8) == HIGH) {
    if (micros() - pulseStart > 1000) break;
  }
  unsigned long pulseEnd = micros();

  return pulseEnd - pulseStart;
}

String get_coil_json() {
  coilReadings[coilIndex] = read_coil_sensor();
  coilIndex = (coilIndex + 1) % NUM_COIL_READINGS;

  String coilJson = "[";
  for (int i = 0; i < NUM_COIL_READINGS; i++) {
    coilJson += String(coilReadings[i]);
    if (i < NUM_COIL_READINGS - 1) coilJson += ", ";
  }
  coilJson += "]";
  return coilJson;
}

void test() {
  generate_clock();
  bmp.performReading();

  String GPS_LAT = GPS.lat;
  String GPS_LON = GPS.lon;
  if (GPS_LAT != "N" && GPS_LAT != "S") GPS_LAT = "N";
  if (GPS_LON != "E" && GPS_LON != "W") GPS_LON = "W";

  String jsonData = "[\"" 
              + session_time_stamp + "\", "
              + RPM_data + ", "
              + String(bmp.temperature) + ", "
              + String(bmp.pressure) + ", "
              + String(ina219.getBusVoltage_V()) + ", \""
              + get_time() + "\", \"" 
              + String(GPS.latitude) + GPS_LAT + "\", \"" 
              + String(GPS.longitude) + GPS_LON + "\", " 
              + String(GPS.altitude) + ", "
              + get_coil_json() + "]";

  Serial.println(jsonData);
  ESP_WIFI_SEND_MODULE.println(jsonData);
}
