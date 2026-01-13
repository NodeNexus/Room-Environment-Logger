/*
 * Raspberry Pi Pico room logger
 * Temperature, humidity, light and gas level, averaged and printed as CSV.
 * tools/serial_to_csv.py saves the rows on a computer with the time.
 */
#include <DHT.h>

const uint8_t DHT_PIN = 2;     // GP2
const uint8_t LIGHT_PIN = A0;  // GP26, LDR with a 10k resistor to GND
const uint8_t GAS_PIN = A1;    // GP27, MQ-135 through a 10k/20k divider (the Pico takes 3.3 V at most)

const unsigned long SAMPLE_MS = 2000;  // the DHT22 needs 2 s between reads
const uint8_t SAMPLES_PER_ROW = 5;     // one row every 10 s

DHT dht(DHT_PIN, DHT22);

struct Average {
  float total = 0;
  uint8_t count = 0;
  void add(float value) {
    if (isnan(value)) return;
    total += value;
    count++;
  }
  // Prints an empty column when nothing could be read, never a made-up zero.
  void print(uint8_t digits) const {
    if (count) Serial.print(total / count, digits);
  }
};

float readPercent(uint8_t pin) {
  return analogRead(pin) * 100.0f / 4095.0f;
}

void setup() {
  Serial.begin(9600);
  analogReadResolution(12);
  dht.begin();
  while (!Serial && millis() < 5000) delay(10);
  Serial.println("uptime_s,temperature_c,humidity_pct,light_pct,gas_pct");
}

void loop() {
  Average temperature, humidity, light, gas;
  for (uint8_t i = 0; i < SAMPLES_PER_ROW; i++) {
    delay(SAMPLE_MS);
    temperature.add(dht.readTemperature());
    humidity.add(dht.readHumidity());
    light.add(readPercent(LIGHT_PIN));
    gas.add(readPercent(GAS_PIN));
  }
  Serial.print(millis() / 1000);
  Serial.print(',');
  temperature.print(1);
  Serial.print(',');
  humidity.print(0);
  Serial.print(',');
  light.print(0);
  Serial.print(',');
  gas.print(1);
  Serial.println();
}
