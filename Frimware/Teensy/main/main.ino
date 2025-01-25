#include "Adafruit_BMP3XX.h"
#include <Adafruit_INA219.h>
#include <Adafruit_GPS.h>

#include "real_time_clock_abstraction.h"

#define BMP_388_ADDRESS 0x77
#define INA_219_ADDRESS 0x40

#define GPSSerial Serial1
#define ESP_WIFI_SEND_MODULE Serial2



Adafruit_BMP3XX bmp;
Adafruit_INA219 ina219(INA_219_ADDRESS);
Adafruit_GPS GPS(&GPSSerial);

uint32_t timer = millis();

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  ESP_WIFI_SEND_MODULE.begin(115200);
  bmp_388_setup();
  ina_219_setup();
  setup_rtc();
  gps_setup();

}

void loop() {
  // put your main code here, to run repeatedly:
  gps_read();
  if (millis() - timer > 1000) {
    timer = millis(); 
    test();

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
  bmp.performReading();
  String GPS_LAT = GPS.lat;
  String GPS_LON = GPS.lon;
  if (GPS_LAT != "N" || GPS_LAT != "S"){
    GPS_LAT = "N";
  }
  if (GPS_LON != "E" || GPS_LON != "W"){
    GPS_LON = "W";
  }
  String  jsonData= "[" 
              + String(bmp.temperature) + ", "
              + String(bmp.pressure) + ", "
              + String(ina219.getBusVoltage_V()) +", \" "
              + get_time() + "\", \""
              + String(GPS.latitude) + GPS_LAT + "\", \""
              + String(GPS.longitude) + GPS_LON + "\", " 
              + String(GPS.altitude) + "]";




  Serial.println(jsonData); 
  ESP_WIFI_SEND_MODULE.println(jsonData); 
}