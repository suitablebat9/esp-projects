#include <DHT.h>
#define DHT_SENSOR_PIN  13 // ESP32 pin GPIO21 connected to DHT11 sensor
#define DHT_SENSOR_TYPE DHT11

//Left pin - Data
//Middle pin - VCC
//Right pin - GND

DHT dht_sensor(DHT_SENSOR_PIN, DHT_SENSOR_TYPE);

void setup() {
  Serial.begin(115200);
  dht_sensor.begin(); // initialize the DHT sensor
}

void loop() {
  float humi  = dht_sensor.readHumidity(); // read humidity
  float tempF = dht_sensor.readTemperature(true); // read temperature in Fahrenheit

  // check whether the reading is successful or not
  if ( isnan(tempF) || isnan(humi)) {
    Serial.println("Failed to read from DHT sensor!");
  } else {
    Serial.print("Humidity: ");
    Serial.print(humi);
    Serial.print("%");

    Serial.print("  |  ");

    Serial.print("Temperature: ");
    Serial.print(tempF);
    Serial.println("°F");
  }

  // wait a 2 seconds between readings
  delay(2000);
}
