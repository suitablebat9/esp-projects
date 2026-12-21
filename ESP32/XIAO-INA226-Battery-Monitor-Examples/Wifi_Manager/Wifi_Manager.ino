#include <WiFi.h>
#include <Wire.h>
#include "INA226_WE.h"
#include <WiFiManager.h>

// INA226 Sensor
INA226_WE ina226 = INA226_WE(0x40);

WiFiServer server(80);

void setup() {
    Serial.begin(115200);
    WiFiManager wifiManager;
    wifiManager.autoConnect("Example-Setup");
    Serial.println("Connected to WiFi");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    
    server.begin();
    
    Wire.begin();
    if (!ina226.init()) {
        Serial.println("Failed to find INA226 chip");
        while (1) { delay(10); }
    }
    Serial.println("INA226 found!");
}

void loop() {
    WiFiClient client = server.available();
    if (client) {
        Serial.println("New Client.");
        String request = client.readStringUntil('\r');
        client.flush();
        
        float busVoltage = ina226.getBusVoltage_V();
        float shuntVoltage = ina226.getShuntVoltage_mV();
        float current_mA = ina226.getCurrent_mA();
        float power_mW = ina226.getBusPower();
        
        String response = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n";
        response += "<html><body><h1>INA226 Sensor Data</h1>";
        response += "<p>Bus Voltage: " + String(busVoltage) + " V</p>";
        response += "<p>Shunt Voltage: " + String(shuntVoltage) + " mV</p>";
        response += "<p>Current: " + String(current_mA) + " mA</p>";
        response += "<p>Power: " + String(power_mW) + " mW</p>";
        response += "</body></html>";
        
        client.print(response);
        delay(10);
        client.stop();
        Serial.println("Client Disconnected.");
    }
    delay(1000);
}