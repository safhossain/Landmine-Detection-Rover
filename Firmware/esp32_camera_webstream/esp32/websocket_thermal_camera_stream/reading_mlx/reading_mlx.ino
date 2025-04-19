#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MLX90640.h>

#define I2C_SDA 14 
#define I2C_SCL 15 
TwoWire I2CSensors = TwoWire(1);

Adafruit_MLX90640 mlx;
float frame[32*24];

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  delay(100);

  I2CSensors.begin(I2C_SDA, I2C_SCL);

  Serial.println("Adafruit MLX90640 Simple Test");
  if (! mlx.begin(MLX90640_I2CADDR_DEFAULT, &I2CSensors)) {
    Serial.println("MLX90640 not found!");
    while (1) delay(10);
  }
  I2CSensors.setClock(1000000);

  mlx.setMode(MLX90640_CHESS);
  mlx.setResolution(MLX90640_ADC_18BIT);
  mlx.setRefreshRate(MLX90640_32_HZ);
}

void loop() {
  delay(63);
  if (mlx.getFrame(frame) != 0) {
    Serial.println("Failed");
  }else{
    int time = millis();
    Serial.println();
    String raw_json="[";
    for (uint8_t h=0; h<24; h++) {
      for (uint8_t w=0; w<32; w++) {
        float t = frame[h*32 + w];
        raw_json += String(t) + ", ";
      }
    }
    raw_json[767]= ']';
    Serial.println(millis()-time);

    // Serial.println("raw_json");
  }
}