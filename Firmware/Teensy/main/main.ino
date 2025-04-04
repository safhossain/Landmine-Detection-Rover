#include "Adafruit_BMP3XX.h"
#include <Adafruit_INA219.h>
#include <Adafruit_GPS.h>

#include "real_time_clock_abstraction.h"

#define BMP_388_ADDRESS 0x77
#define INA_219_ADDRESS 0x40

#define GPSSerial Serial1
/* 
not a typo
esp module is connected to the Tx pin 2 of the teensy
the pico is connected to the Rx pin 2 of the teensy
*/
#define ESP_WIFI_SEND_MODULE Serial2 
#define PICO_RPM_READ_MODULE Serial2 

#define CLOCK_TO_PICO 4
#define PICO_INTERRYPT_REQUEST 5


Adafruit_BMP3XX bmp;
Adafruit_INA219 ina219(INA_219_ADDRESS);
Adafruit_GPS GPS(&GPSSerial);

uint32_t timer = millis();
// this tells us the teensy is alive
bool led_status = true;

bool system_clock = true;
String RPM_data = "";

String session_time_stamp;

void recieve_rpm_data(){
  RPM_data ="";
  if(PICO_RPM_READ_MODULE.available()){
    RPM_data = PICO_RPM_READ_MODULE.readStringUntil('|');
  }
  // Serial.println(RPM_data);
}

void setup() {
  // put your setup code here, to run once:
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
  // put your main code here, to run repeatedly:
  gps_read();
  if (millis() - timer > 1000) {
    timer = millis(); 
    test();
    digitalWrite(LED_BUILTIN, led_status);
    led_status = !led_status;
  }
}


void bmp_388_setup(){
  bmp.begin_I2C(BMP_388_ADDRESS);
  // Set up oversampling and filter initialization
  bmp.setTemperatureOversampling(BMP3_OVERSAMPLING_8X);
  bmp.setPressureOversampling(BMP3_OVERSAMPLING_4X);
  bmp.setIIRFilterCoeff(BMP3_IIR_FILTER_COEFF_3);
  bmp.setOutputDataRate(BMP3_ODR_50_HZ);
}

void ina_219_setup(){
  ina219.begin();
  ina219.setCalibration_16V_400mA();
}

void gps_setup(){
  GPS.begin(9600);
  // turn on RMC (recommended minimum) and GGA (fix data) including altitude
  GPS.sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA);
  GPS.sendCommand(PMTK_SET_NMEA_UPDATE_1HZ); // 1 Hz update rate 
  delay(1000);

}

void gps_read(){
  GPS.read();  
  GPS.newNMEAreceived();
  GPS.parse(GPS.lastNMEA());
}

void test(){
  generate_clock();
  bmp.performReading();
  String GPS_LAT = GPS.lat;
  String GPS_LON = GPS.lon;
  if (GPS_LAT != "N" && GPS_LAT != "S"){
    GPS_LAT = "N"; //fallback
  }
  if (GPS_LON != "E" && GPS_LON != "W"){
    GPS_LON = "W"; //fallback
  }  

  String  jsonData= "[\"" 
              + session_time_stamp + "\", "
              + RPM_data + ", "
              + String(bmp.temperature) + ", "
              + String(bmp.pressure) + ", "
              + String(ina219.getBusVoltage_V()) +", \""
              + get_time() + "\", \""
              + String(GPS.latitude) + GPS_LAT + "\", \""
              + String(GPS.longitude) + GPS_LON + "\", " 
              + String(GPS.altitude) + "]";




  Serial.println(jsonData); 
  ESP_WIFI_SEND_MODULE.println(jsonData); 
}

void generate_clock(){
    if (system_clock){
      digitalWrite(CLOCK_TO_PICO, HIGH);
    }
    else{
      digitalWrite(CLOCK_TO_PICO, LOW);
    }
    system_clock = !system_clock;
}