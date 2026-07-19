#include <Wire.h>
#include <Adafruit_TCS34725.h>

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_614MS, TCS34725_GAIN_1X);

void setup() {
  Serial.begin(9600);

  if (tcs.begin()){
    Serial.println("Sensor Found");
  } else {
    Serial.println("Sensor Not Found");
    while(1);
  }
}

void loop() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);

  if (c > 50){
    float sum = c;
    float red = r / sum;
    float green = g / sum;
    float blue = b / sum;

    Serial.print("R: "); Serial.print(r); Serial.print(" ");
    Serial.print("G: "); Serial.print(g); Serial.print(" ");
    Serial.print("R: "); Serial.print(b); Serial.print(" ");
    Serial.print("C: "); Serial.print(sum); Serial.print(" ");

    uint16_t colorTemp = tcs.calculateColorTemperature(r, g, b);
    uint16_t lux = tcs.calculateLux(r, g, b);

    Serial.print("Temp: "); Serial.print(colorTemp, DEC); Serial.print(" K -");
    Serial.print("Lux: "); Serial.print(lux, DEC);

    if (red > green && red > blue) {
      Serial.println("RED");
    } else if (green > red && green > blue) {
      Serial.println("GREEN");
    } else if (blue > red && blue > green) {
      Serial.println("BLUE");
    }
  } else {
    Serial.println("Gak tau warna apa");
  }

  delay(1000);
}
