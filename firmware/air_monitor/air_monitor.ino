#include <DHT.h>

const int DHT_PIN = 15; // Temperature and Humidity Sensor
const int GAS_PIN = 34; // Gas Sensor Stand in
const int DUST_PIN = 35; // Dust Sensor Stand in

DHT dht(DHT_PIN, DHT22);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("time_ms, temp_C, humidity, gas_raw, dust_raw");
}

void loop() {
  float tempC = dht.readTemperature();
  float hum = dht.readHumidity();
  int gas = analogRead(GAS_PIN); // 0 to 4095
  int dust = analogRead(DUST_PIN); // 0 to 4095

  Serial.printf("%lu,%.1f,%.1f,%d,%d\n", millis(), tempC, hum, gas, dust);
  delay(2000);
}
