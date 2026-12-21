#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

AsyncWebServer server(80);
AsyncEventSource events("/events");

unsigned long interval = 0;
unsigned long lastTrigger = 0;
bool timerActive = false;
bool focusActive = false;

#define TRIGGER_PIN 0  // For shutter
#define FOCUS_PIN 1    // For focus

void triggerCamera() {
    digitalWrite(TRIGGER_PIN, LOW);
    delay(1000);
    digitalWrite(TRIGGER_PIN, HIGH);
}

void setup() {
    Serial.begin(115200);
    pinMode(TRIGGER_PIN, OUTPUT);
    pinMode(FOCUS_PIN, OUTPUT);
    digitalWrite(TRIGGER_PIN, HIGH);
    digitalWrite(FOCUS_PIN, HIGH);

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }
    Serial.println("Connected to WiFi");

    server.on("/take-photo", HTTP_GET, [](AsyncWebServerRequest *request){
        triggerCamera();
        request->send(200, "text/plain", "Photo taken");
    });

    server.on("/focus-toggle", HTTP_GET, [](AsyncWebServerRequest *request){
        focusActive = !focusActive;
        digitalWrite(FOCUS_PIN, focusActive ? LOW : HIGH);
        request->send(200, "text/plain", focusActive ? "Focus ON" : "Focus OFF");
    });

    server.on("/set-timer", HTTP_GET, [](AsyncWebServerRequest *request){
        if (request->hasParam("interval")) {
            interval = request->getParam("interval")->value().toInt() * 1000;
            timerActive = interval > 0;
            lastTrigger = millis();
        }
        request->send(200, "text/plain", "Timer set");
    });

    server.on("/stop-timer", HTTP_GET, [](AsyncWebServerRequest *request){
        timerActive = false;
        request->send(200, "text/plain", "Timer stopped");
    });

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        String html = R"rawliteral(
            <!DOCTYPE html>
            <html>
            <head>
                <title>Camera Control</title>
                <style>
                    body {
                        background-color: #121212;
                        color: #ffffff;
                        font-family: Arial, sans-serif;
                        display: flex;
                        flex-direction: column;
                        align-items: center;
                        justify-content: center;
                        height: 100vh;
                    }
                    button {
                        background-color: #1e1e1e;
                        color: white;
                        border: 1px solid #444;
                        padding: 10px 20px;
                        margin: 5px;
                        border-radius: 5px;
                        cursor: pointer;
                    }
                    button:hover {
                        background-color: #333;
                    }
                    input {
                        background-color: #1e1e1e;
                        color: white;
                        border: 1px solid #444;
                        padding: 5px;
                        margin: 5px;
                        border-radius: 5px;
                    }
                </style>
            </head>
            <body>
                <h2>Camera Trigger</h2>
                <button onclick="fetch('/take-photo')">Take Photo</button>
                <button id="focusBtn" onclick="toggleFocus()">Toggle Focus</button><br>
                <input type='number' id='interval' placeholder='Interval (s)'>
                <button onclick="setTimer()">Start Timer</button>
                <button onclick="fetch('/stop-timer')">Stop Timer</button>
                <script>
                    function setTimer() {
                        let v = document.getElementById('interval').value;
                        fetch(`/set-timer?interval=${v}`);
                    }
                    function toggleFocus() {
                        fetch('/focus-toggle')
                            .then(response => response.text())
                            .then(state => {
                                document.getElementById('focusBtn').innerText = state === 'Focus ON' ? 'Turn Focus Off' : 'Turn Focus On';
                            });
                    }
                </script>
            </body>
            </html>
        )rawliteral";
        request->send(200, "text/html", html);
    });

    server.begin();
}

void loop() {
    if (timerActive && millis() - lastTrigger >= interval) {
        triggerCamera();
        lastTrigger = millis();
    }
}
