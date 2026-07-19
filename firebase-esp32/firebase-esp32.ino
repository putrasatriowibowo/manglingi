#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_TCS34725.h>

const char* SSID = "Akbar_wahyu";
const char* PASSWORD = "Akbar123";
const char* FIREBASE_URL = "https://manglingiunnes-default-rtdb.asia-southeast1.firebasedatabase.app/scan_result.json";

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_614MS, TCS34725_GAIN_1X);
const uint8_t SDA_PIN = 3;
const uint8_t SCL_PIN = 2;
const uint8_t LED_PIN = 4;
uint8_t ledBright = 0;
uint16_t r, g, b, c, colorTemp, lux;
uint16_t rRaw, rRawMin, rRawMax, gRaw, gRawMin, gRawMax, bRaw, bRawMin, bRawMax;
uint8_t rMin, rMax, gMin, gMax, bMin, bMax;

char option;
bool isAuto = true;
bool lock = true;

long oldTime;


void setup() {
  Serial.begin(115200);
  findSensor();
  connectWifi();
}

void loop() {
  mainPage();

  findColor();
  changeLedBrightness();
  delay(2000);
}

void mainPage() {
  if (Serial.available() > 0){
    if (millis() - oldTime > 1000){
      
    }
  }
}

void readInput() {
  if (Serial.available() == 1) option = Serial.read();
  else {
    Serial.println("Only input 1 character");
    while (Serial.available() > 0) Serial.read();
  }
}

void menuPage() {

  showMenu();
}

void showMenu() {
  Serial.println("-----MENU-----");
  Serial.println("'r' = callibrate r value");
  Serial.println("'g' = callibrate g value");
  Serial.println("'b' = callibrate b value");
  Serial.println("'i' = integration time");
  Serial.println("'x' = gain");
  Serial.println("'l' = led brightness");
  Serial.println("'a' = !isAuto");
}

void findColor() {
  tcs.getRawData(&r, &g, &b, &c);
  colorTemp = tcs.calculateColorTemperature(r, g, b);
  lux = tcs.calculateLux(r, g, b);

  // coklat
  // r = constrain(map(r, 678, 1062, 227, 252), 0, 255);
  // g = constrain(map(g, 689, 1189, 164, 225), 0, 255);
  // b = constrain(map(b, 476, 835, 104, 192), 0, 255);

  // hitam putih
  // r = constrain(map(r, 989, 5732, 0, 255), 0, 255);
  // g = constrain(map(g, 1545, 8853, 0, 255), 0, 255);
  // b = constrain(map(b, 1428, 7854, 0, 255), 0, 255);

  // rgb
  r = constrain(map(r, 1146, 3310, 0, 255), 0, 255);
  g = constrain(map(g, 2023, 4233, 0, 255), 0, 255);
  b = constrain(map(b, 1741, 3908, 0, 255), 0, 255);


  sendData(r, g, b);
}

void sendData(int r, int g, int b) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(FIREBASE_URL);
    http.addHeader("Content-Type", "application/json");

    // Build JSON
    String payload = "{";
    payload += "\"red\":" + String(r) + ",";
    payload += "\"green\":" + String(g) + ",";
    payload += "\"blue\":" + String(b) + ",";
    payload += "\"status\":\"Testing\"";
    payload += "}";

    Serial.println("Pushing data...");
    int httpCode = http.PUT(payload);

    if (httpCode == 200) {
      Serial.println("Success");
      // Serial.println(http.getString());
    } else {
      Serial.print("Failed, HTTP code: ");
      Serial.println(httpCode);
      // Serial.println(http.getString());
    }
    http.end();

  } else {
    Serial.println("disconnected, reconnecting...");
    WiFi.reconnect();
  }
}

void changeLedBrightness() {
  if (Serial.available()) {
    ledBright = Serial.parseInt();
    while (Serial.available() > 0) {
      Serial.read();
    }
    if (ledBright >= 0 && ledBright <= 255) {
      analogWrite(LED_PIN, ledBright);
    } else {
      analogWrite(LED_PIN, 0);
    }
  }
}

void connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("Free heap: ");
  Serial.println(ESP.getFreeHeap());
}

void findSensor() {
  delay(2000);
  Serial.println("init I2C");
  Wire.begin(SDA_PIN, SCL_PIN);

  delay(200);
  if (tcs.begin()) {
    Serial.println("tcs34725 found");
    pinMode(LED_PIN, OUTPUT);
    analogWrite(LED_PIN, ledBright);
  } else {
    while (1) {
      Serial.println("tcs34725 not found");
      delay(2000);
    }
  }
}