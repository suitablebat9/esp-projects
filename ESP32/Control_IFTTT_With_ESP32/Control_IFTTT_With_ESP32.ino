#include <WiFi.h>
#include <HTTPClient.h>

// Your WiFi credentials
const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

// Your IFTTT webhook URLs
const char* iftttUrls[10] = {
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint",
  "https://example.invalid/endpoint"
};

// GPIO pins for input
const int inputPins[10] = {1, 0, 2, 2, 2, 2, 2, 2, 2, 18};

// Array to store the last state of the input pins
int lastState[10] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};

void setup() {
  Serial.begin(115200);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // Initialize the input pins
  for (int i = 0; i < 10; i++) {
    pinMode(inputPins[i], INPUT_PULLUP);
  }
}

void loop() {
  for (int i = 0; i < 10; i++) {
    int currentState = digitalRead(inputPins[i]);

    if (currentState == LOW && lastState[i] == HIGH) {
      // Pin was just touched to ground, trigger the IFTTT applet
      triggerIFTTT(iftttUrls[i]);
    }

    lastState[i] = currentState;
  }
}

void triggerIFTTT(const char* url) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(url);
    int httpResponseCode = http.GET();
    if (httpResponseCode > 0) {
      Serial.print("IFTTT triggered, response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error triggering IFTTT, response code: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  } else {
    Serial.println("Error in WiFi connection");
  }
}
