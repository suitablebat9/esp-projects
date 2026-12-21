#include <WiFi.h>

const char* ssid = "YOUR_SSID";  // Replace with your SSID
const char* password = "YOUR_PASSWORD";  // Replace with your WiFi password

WiFiServer server(80);

// Define the GPIO pins connected to the LEDs
const int ledPins[10] = {0, 1, 2, 3, 3, 3, 3, 3, 3, 3}; //GPIO pin connected to GND on LED or IN1 on relay. Other end connected to power
bool ledStates[10] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH, HIGH}; // Initial states

void setup() {
  Serial.begin(115200);

  // Initialize LED pins as outputs and set them to initial states
  for (int i = 0; i < 10; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], ledStates[i]);
  }

  // Connect to Wi-Fi
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // Start the server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New Client.");
    String currentLine = "";
    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        if (c == '\n') {
          if (currentLine.length() == 0) {
            // HTTP response header
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();

            // HTML content
            client.println("<html>");
            client.println("<body>");
            client.println("<h1>ESP32 Web Server</h1>");
            for (int i = 0; i < 10; i++) {
              client.print("<p><a href=\"/LED");
              client.print(i);
              client.print("_");
              client.print(ledStates[i] ? "OFF" : "ON"); // Show correct state on the button
              client.print("\">Turn ");
              client.print(ledStates[i] ? "OFF" : "ON"); // Show correct action on the button
              client.print(" LED ");
              client.print(i);
              client.println("</a></p>");
            }
            client.println("</body>");
            client.println("</html>");
            
            break;
          } else {
            // Parse the request
            for (int i = 0; i < 10; i++) {
              String onCommand = "GET /LED" + String(i) + "_ON";
              String offCommand = "GET /LED" + String(i) + "_OFF";
              if (currentLine.startsWith(onCommand)) {
                ledStates[i] = HIGH;
                digitalWrite(ledPins[i], ledStates[i]);
                Serial.print("LED ");
                Serial.print(i);
                Serial.println(" ON");
              } else if (currentLine.startsWith(offCommand)) {
                ledStates[i] = LOW;
                digitalWrite(ledPins[i], ledStates[i]);
                Serial.print("LED ");
                Serial.print(i);
                Serial.println(" OFF");
              }
            }
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    client.stop();
    Serial.println("Client Disconnected.");
  }
}
