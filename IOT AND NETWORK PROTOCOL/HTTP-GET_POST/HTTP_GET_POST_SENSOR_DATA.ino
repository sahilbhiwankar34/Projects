#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11

#define PIR_PIN 27
#define FLAME_PIN 26

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

  dht.begin();

  pinMode(PIR_PIN, INPUT);
  pinMode(FLAME_PIN, INPUT);

  Serial.println("Smart Environmental Monitoring");
  Serial.println("Sensor Testing Started");
  delay(2000);
}

void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int motion = digitalRead(PIR_PIN);
  int flame = digitalRead(FLAME_PIN);

  Serial.println("--------------------------");

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11: Reading Failed");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  if (motion == HIGH) {
    Serial.println("Motion: DETECTED");
  } else {
    Serial.println("Motion: NOT DETECTED");
  }

  // Most comparator-based flame modules are active LOW
  if (flame == LOW) {
    Serial.println("Flame: DETECTED");
  } else {
    Serial.println("Flame: NOT DETECTED");
  }

  delay(2000);
}