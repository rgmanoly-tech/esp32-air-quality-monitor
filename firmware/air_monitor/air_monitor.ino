#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#include <SD.h>

const int DHT_PIN = 15;   // temperature and humidity sensor
const int GAS_PIN = 34;   // gas sensor stand-in
const int DUST_PIN = 35;  // dust sensor stand-in
const int SD_CS = 5;      // SD card select

DHT dht(DHT_PIN, DHT22);
Adafruit_SSD1306 display(128, 64, &Wire, -1);
bool sdReady = false;

// One set of sensor readings
struct Readings {
  float tempC;
  float hum;
  int gas;   // 0 to 4095
  int dust;  // 0 to 4095
};

Readings readSensors() {
  Readings r;
  r.tempC = dht.readTemperature();
  r.hum = dht.readHumidity();
  r.gas = analogRead(GAS_PIN);
  r.dust = analogRead(DUST_PIN);
  return r;
}

void printReadings(Readings r) {
  Serial.printf("%lu,%.1f,%.1f,%d,%d\n", millis(), r.tempC, r.hum, r.gas, r.dust);
}

void showReadings(Readings r) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Temp C: ");
  display.println(r.tempC, 1);
  display.print("Humidity: ");
  display.println(r.hum, 1);
  display.print("Gas: ");
  display.println(r.gas);
  display.print("Dust: ");
  display.println(r.dust);
  display.display();
}

void logReadings(Readings r) {
  if (!sdReady) return;

  File file = SD.open("/data.csv", FILE_APPEND);
  if (!file) {
    Serial.println("Could not open file");
    return;
  }
  file.printf("%lu,%.1f,%.1f,%d,%d\n", millis(), r.tempC, r.hum, r.gas, r.dust);
  file.close();
}

// Prints the whole log, for checking it
void printLog() {
  File file = SD.open("/data.csv", FILE_READ);
  if (!file) return;

  Serial.println("--- file ---");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
  }
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  sdReady = SD.begin(SD_CS);
  if (sdReady) {
    File file = SD.open("/data.csv", FILE_WRITE);  // starts a fresh log
    if (file) {
      file.println("time_ms,temp_C,humidity,gas_raw,dust_raw");
      file.close();
    }
  } else {
    Serial.println("SD card not found");
  }

  Serial.println("time_ms,temp_C,humidity,gas_raw,dust_raw");
}

void loop() {
  Readings now = readSensors();
  printReadings(now);
  showReadings(now);
  logReadings(now);
  // printLog();   // remove the // to check the file
  delay(2000);
}
