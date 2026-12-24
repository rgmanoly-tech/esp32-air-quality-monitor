#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int DHT_PIN = 15; // Temperature and Humidity Sensor
const int GAS_PIN = 34; // Gas Sensor Stand in
const int DUST_PIN = 35; // Dust Sensor Stand in

DHT dht(DHT_PIN, DHT22);

struct Readings {
  float tempC;
  float hum;
  int gas; //0 to 4095
  int dust; //0 to 4095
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
  Serial.printf("%lu,%.1f,%.1f,%d,%d\n",millis(),r.tempC,r.hum,r.gas,r.dust);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("time_ms, temp_C, humidity, gas_raw, dust_raw");
}

void loop() {
Readings now = readSensors();
printReadings(now);
delay(2000);
}
