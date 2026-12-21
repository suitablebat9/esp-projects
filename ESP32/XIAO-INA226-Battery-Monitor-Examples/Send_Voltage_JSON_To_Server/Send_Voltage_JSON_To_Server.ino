#include <Wire.h>
#include <INA226_WE.h>
#include <WiFi.h>
#include <HTTPClient.h>

#define I2C_ADDRESS 0x40
 
INA226_WE ina226 = INA226_WE(I2C_ADDRESS);

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

const char* serverUrl = "https://example.invalid/endpoint"; // Replace with your server endpoint
 
void setup() {
  Serial.begin(115200);
  while (!Serial);
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");

  Wire.begin();
  ina226.init();
 
  /* Set Number of measurements for voltage to be averaged
    Mode *     * Number of samples
    AVERAGE_1            1 (default)
    AVERAGE_4            4
    AVERAGE_16          16
    AVERAGE_64          64
    AVERAGE_128        128
    AVERAGE_256        256
    AVERAGE_512        512
    AVERAGE_1024      1024*/
 
  ina226.setAverage(AVERAGE_16);
 
  ina226.waitUntilConversionCompleted(); //if you comment this line the first data might be zero
}
 
void loop()
{
  float batteryVoltage_V = 0.0;

  float voltageCorrection = -.22; //Change value for voltage correction
 
  ina226.readAndClearFlags();

  batteryVoltage_V = ina226.getBusVoltage_V() + voltageCorrection;
 
  Serial.print("Battery Voltage [V]: "); Serial.println(batteryVoltage_V);

  Serial.println();

  // Send voltage to server
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    // Create JSON payload
    String payload = "{\"voltage\": " + String(batteryVoltage_V, 2) + "}";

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