#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

#define DHT_SENSOR_PIN  2 // ESP32 pin GPIO21 connected to DHT11 sensor
#define DHT_SENSOR_TYPE DHT11

//Left pin - Data
//Middle pin - VCC
//Right pin - GND

DHT dht_sensor(DHT_SENSOR_PIN, DHT_SENSOR_TYPE);

// Wi-Fi credentials
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Node-RED server details
const char* serverUrl = "https://example.invalid/endpoint"; // Replace with your Node-RED endpoint

void setup() {
  Serial.begin(115200);
  pinMode(A0, INPUT); // ADC
  dht_sensor.begin(); // initialize the DHT sensor

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
}

void loop() {
  uint32_t Vbatt = 0;
  for (int i = 0; i < 128; i++) {
    Vbatt += analogReadMilliVolts(A0); // ADC with correction
  }
  const float R1 = 6530; // Resistor 1 value
  const float R2 = 1952; // Resistor 2 value
  float Mult = (R2 + R1) / R2;
  float Vbattf = Mult * Vbatt / 128 / 1000.0 + .45; // attenuation ratio 1/2, mV --> V

  // Print the voltage to Serial Monitor
  Serial.print("Battery Voltage: ");
  Serial.println(Vbattf, 3);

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

  // Send voltage to Node-RED server
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    // Create JSON payload
String payload = "{\"voltage\": " + String(Vbattf, 3) + ", \"temp\": " + String(tempF, 2) +", \"humidity\": " + String(humi, 2) + "}";


    // Send HTTP POST request
    int httpResponseCode = http.POST(payload);

    if (httpResponseCode > 0) {
      Serial.print("Response Code: ");
      Serial.println(httpResponseCode);
      String response = http.getString();
      Serial.print("Response: ");
      Serial.println(response);
    } else {
      Serial.print("Error Sending Data: ");
      Serial.println(http.errorToString(httpResponseCode).c_str());
    }
    http.end();
  } else {
    Serial.println("Wi-Fi disconnected");
  }


  delay(1000);
}