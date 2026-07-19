#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_TCS34725.h>
#include <Preferences.h>

String SSID;
String password;
const char* FIREBASE_URL = "https://manglingiunnes-default-rtdb.asia-southeast1.firebasedatabase.app/scan_result.json";

Preferences preferences;

const uint8_t integrationTimeOption[] = {
  TCS34725_INTEGRATIONTIME_2_4MS,
  TCS34725_INTEGRATIONTIME_24MS,
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_INTEGRATIONTIME_60MS,
  TCS34725_INTEGRATIONTIME_101MS,
  TCS34725_INTEGRATIONTIME_120MS,
  TCS34725_INTEGRATIONTIME_154MS,
  TCS34725_INTEGRATIONTIME_180MS,
  TCS34725_INTEGRATIONTIME_199MS,
  TCS34725_INTEGRATIONTIME_240MS,
  TCS34725_INTEGRATIONTIME_300MS,
  TCS34725_INTEGRATIONTIME_360MS,
  TCS34725_INTEGRATIONTIME_401MS,
  TCS34725_INTEGRATIONTIME_420MS,
  TCS34725_INTEGRATIONTIME_480MS,
  TCS34725_INTEGRATIONTIME_499MS,
  TCS34725_INTEGRATIONTIME_540MS,
  TCS34725_INTEGRATIONTIME_600MS,
  TCS34725_INTEGRATIONTIME_614MS
};

const tcs34725Gain_t gainOption[] = {
  TCS34725_GAIN_1X,
  TCS34725_GAIN_4X,
  TCS34725_GAIN_16X,
  TCS34725_GAIN_60X
};

uint8_t integrationTime;
tcs34725Gain_t gain;

Adafruit_TCS34725 tcs = Adafruit_TCS34725(integrationTime, gain);
const uint8_t SDA_PIN = 3;
const uint8_t SCL_PIN = 2;
const uint8_t LED_PIN = 4;
uint8_t ledBrightness;
uint16_t r, g, b, c, colorTemp, lux;
uint16_t rRaw, rRawMin, rRawMax, gRaw, gRawMin, gRawMax, bRaw, bRawMin, bRawMax;
uint8_t rMin, rMax, gMin, gMax, bMin, bMax;

// ----------GLOBAL VARIABLE----------
char option;
uint8_t inputInt;
String inputString;
bool isAuto;
bool lock = true;
long oldTime;

void setup() {
  initSerial();
  initData();
  initTcs();
  configWifi();
}

void loop() {
  mainPage();
}

void mainPage() {
  if (isAuto) {
    if (Serial.available() > 0) { 
      option = Serial.read();
      switch (option) {
        case 'm':
          menuPage();
          break;
      }
    }
    if (millis() - oldTime > 2000) {
      oldTime = millis();
      findColor();
    }
  } else {
    while (Serial.available() == 0);
    option = Serial.read();
    switch (option) {
      case 'm':
        menuPage();
        break;
      case 'p':
        findColor();
        break;
    }
  }
}

void menuPage() {
  Serial.println();
  Serial.println("=====DATA=====");
  Serial.print("integrationTime: "); Serial.println(integrationTime);
  Serial.print("gain: "); Serial.println(gain);
  Serial.print("ledBrightness: "); Serial.println(ledBrightness);
  Serial.print("rRawMin: "); Serial.println(rRawMin);
  Serial.print("gRawMin: "); Serial.println(gRawMin);
  Serial.print("bRawMin: "); Serial.println(bRawMin);
  Serial.print("rRawMax: "); Serial.println(rRawMax);
  Serial.print("gRawMax: "); Serial.println(gRawMax);
  Serial.print("bRawMax: "); Serial.println(bRawMax);
  Serial.print("rMin: "); Serial.println(rMin);
  Serial.print("gMin: "); Serial.println(gMin);
  Serial.print("bMin: "); Serial.println(bMin);
  Serial.print("rMax: "); Serial.println(rMax);
  Serial.print("gMax: "); Serial.println(gMax);
  Serial.print("bMax: "); Serial.println(bMax);
  Serial.print("isAuto: "); Serial.println(isAuto);

  Serial.println("=====MENU=====");
  Serial.println((isAuto) ? "'m' = switch to manual" : "'m' = switch to auto");
  Serial.println("'i' = configIntegrationTime");
  Serial.println("'x' = configGain");
  Serial.println("'l' = configLedBrightness");
  Serial.println("'c' = callibration");
  while (Serial.available() == 0);
  option = Serial.read();

  Serial.println();
  switch (option) {
    Serial.println();
    case 'm':
      switchMode();
      break;
    case 'i':
      configIntegrationTime();
      break;
    case 'x':
      configGain();
      break;
    case 'l':
      configLedBrightness();
      break;
    case 'c':
      calibrate();
      break;
  }
}

void initSerial() {
  Serial.begin(115200);
  while (!Serial);
}

void initData(){
  preferences.begin("tcs", true);

  integrationTime = preferences.getUChar("integrationTime");
  gain = (tcs34725Gain_t) preferences.getInt("gain");
  ledBrightness = preferences.getUChar("ledBrightness");
  rRawMin = preferences.getUShort("rRawMin");
  gRawMin = preferences.getUShort("gRawMin");
  bRawMin = preferences.getUShort("bRawMin");
  rRawMax = preferences.getUShort("rRawMax");
  gRawMax = preferences.getUShort("gRawMax");
  bRawMax = preferences.getUShort("bRawMax");
  rMin = preferences.getUChar("rMin");
  gMin = preferences.getUChar("gMin");
  bMin = preferences.getUChar("bMin");
  rMax = preferences.getUChar("rMax");
  gMax = preferences.getUChar("gMax");
  bMax = preferences.getUChar("bMax");
  isAuto = preferences.getBool("isAuto");

  preferences.end();
}

void configIntegrationTime() {
  preferences.begin("tcs", false);
  Serial.println("1. 2.4ms");
  Serial.println("2. 24ms");
  Serial.println("3. 50ms");
  Serial.println("4. 60ms");
  Serial.println("5. 101ms");
  Serial.println("6. 120ms");
  Serial.println("7. 154ms");
  Serial.println("8. 180ms");
  Serial.println("9. 199ms");
  Serial.println("10. 240ms");
  Serial.println("11. 300ms");
  Serial.println("12. 360ms");
  Serial.println("13. 401ms");
  Serial.println("14. 420ms");
  Serial.println("15. 480ms");
  Serial.println("16. 499ms");
  Serial.println("17. 540ms");
  Serial.println("18. 600ms");
  Serial.println("19. 614ms");
  Serial.print("integrationTime: ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("integrationTime", integrationTimeOption[inputInt - 1]);
  integrationTime = preferences.getUChar("integrationTime");
  Serial.println(inputInt);
  preferences.end();
  tcs.setIntegrationTime(integrationTime);
}

void configGain() {
  preferences.begin("tcs", false);
  Serial.println("1. 1x");
  Serial.println("2. 4x");
  Serial.println("3. 16x");
  Serial.println("4. 60x");
  Serial.print("gain: ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putInt("gain", (int)gainOption[inputInt - 1]);
  gain = (tcs34725Gain_t)(preferences.getInt("gain"));
  Serial.println(inputInt);
  preferences.end();
  tcs.setGain(gain);
}

void configLedBrightness() {
  preferences.begin("tcs", false);
  Serial.print("ledBrightness: ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("ledBrightness", inputInt);
  ledBrightness = preferences.getUChar("ledBrightness");
  Serial.println(inputInt);
  preferences.end();
  analogWrite(LED_PIN, ledBrightness);
}

void initTcs() {
  pinMode(LED_PIN, OUTPUT);
  analogWrite(LED_PIN, ledBrightness);
  Wire.begin(SDA_PIN, SCL_PIN);
  delay(200);
  if (!tcs.begin()) {
    while (true) {
      Serial.println("tcs34725 not found");
      delay(2000);
    }
  }
}

void configWifi() {
  while (true) {
    preferences.begin("wifi", false);

    // ==========SSID==========
    Serial.print("ssid: ");
    while (Serial.available() == 0);
    inputString = Serial.readString();
    preferences.putString("ssid", inputString);
    SSID = preferences.getString("ssid");
    Serial.println(inputString);

    // ==========PASSWORD==========
    Serial.print("password: ");
    while (Serial.available() == 0);
    inputString = Serial.readString();
    preferences.putString("password", inputString);
    password = preferences.getString("password");
    Serial.println(inputString);

    preferences.end();

    // ==========CONNECT==========
    WiFi.mode(WIFI_STA);
    WiFi.begin(SSID, password);
    Serial.print("Connecting");

    int i = 0;
    while ((WiFi.status() != WL_CONNECTED) && (i < 10)) {
      delay(1000);
      Serial.print(".");
      i++;
    }
    Serial.println();
    if (i == 10) {
      WiFi.disconnect(true);
      Serial.println("Can't Connect");
      delay(100);
      continue;
    }
    Serial.println("WiFi Connected!");
    Serial.print("Free heap: ");
    Serial.println(ESP.getFreeHeap());
    break;
  }
}

void calibrate(){
  preferences.begin("tcs", false);

  Serial.println("Place to dark color, then input any key");
  while (Serial.available() == 0);
  while (Serial.available() > 0) Serial.read();
  tcs.getRawData(&rRaw, &gRaw, &bRaw, &c);
  preferences.putUShort("rRawMin", rRaw);
  rRawMin = preferences.getUShort("rRawMin");
  preferences.putUShort("gRawMin", gRaw);
  gRawMin = preferences.getUShort("gRawMin");
  preferences.putUShort("bRawMin", bRaw);
  bRawMin = preferences.getUShort("bRawMin");
  Serial.print("rRawMin = ");
  Serial.println(rRawMin);
  Serial.print("gRawMin = ");
  Serial.println(gRawMin);
  Serial.print("bRawMin = ");
  Serial.println(bRawMin);

  Serial.println();

  Serial.println("Place to light color, then input any key");
  while (Serial.available() == 0);
  while (Serial.available() > 0) Serial.read();
  tcs.getRawData(&rRaw, &gRaw, &bRaw, &c);
  preferences.putUShort("rRawMax", rRaw);
  rRawMax = preferences.getUShort("rRawMax");
  preferences.putUShort("gRawMax", gRaw);
  gRawMax = preferences.getUShort("gRawMax");
  preferences.putUShort("bRawMax", bRaw);
  bRawMax = preferences.getUShort("bRawMax");
  Serial.print("rRawMax = ");
  Serial.println(rRawMax);
  Serial.print("gRawMax = ");
  Serial.println(gRawMax);
  Serial.print("bRawMax = ");
  Serial.println(bRawMax);

  Serial.println();

  Serial.println("Input the following parameter:");

  Serial.print("rMin = ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("rMin", inputInt);
  rMin = preferences.getUChar("rMin");
  Serial.println(rMin);

  Serial.print("gMin = ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("gMin", inputInt);
  gMin = preferences.getUChar("gMin");
  Serial.println(gMin);

  Serial.print("bMin = ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("bMin", inputInt);
  bMin = preferences.getUChar("bMin");
  Serial.println(bMin);

  Serial.print("rMax = ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("rMax", inputInt);
  rMax = preferences.getUChar("rMax");
  Serial.println(rMax);

  Serial.print("gMax = ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("gMax", inputInt);
  gMax = preferences.getUChar("gMax");
  Serial.println(gMax);

  Serial.print("bMax = ");
  while (Serial.available() == 0);
  inputInt = Serial.parseInt();
  preferences.putUChar("bMax", inputInt);
  bMax = preferences.getUChar("bMax");
  Serial.println(bMax);

  preferences.end();

  Serial.println("Callibration Complete");
}

void switchMode(){
  preferences.begin("tcs", false);
  if (isAuto) {
    preferences.putBool("isAuto", false);
    isAuto = preferences.getBool("isAuto");
    Serial.println("switch to manual");
  } else {
    preferences.putBool("isAuto", true);
    isAuto = preferences.getBool("isAuto");
    Serial.println("switch to auto");
  }
  preferences.end();
}

void findColor() {
  tcs.getRawData(&rRaw, &gRaw, &bRaw, &c);
  // colorTemp = tcs.calculateColorTemperature(r, g, b);
  // lux = tcs.calculateLux(r, g, b);

  // rgb
  r = constrain(map(rRaw, rRawMin, rRawMax, rMin, rMax), 0, 255);
  g = constrain(map(gRaw, gRawMin, gRawMax, gMin, gMax), 0, 255);
  b = constrain(map(bRaw, bRawMin, bRawMax, bMin, bMax), 0, 255);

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

    Serial.println("Sending:");
    Serial.print("r = ");
    Serial.println(r);
    Serial.print("g = ");
    Serial.println(g);
    Serial.print("b = ");
    Serial.println(b);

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