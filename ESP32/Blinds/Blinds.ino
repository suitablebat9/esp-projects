#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials
const char* ssid = "YOUR_SSID"; // Replace with your SSID
const char* password = "YOUR_PASSWORD"; // Replace with your WiFi password

// Define motor control pins
#define MOTOR1_IN1 14
#define MOTOR1_IN2 27
#define MOTOR1_IN3 26
#define MOTOR1_IN4 25

#define MOTOR2_IN1 19
#define MOTOR2_IN2 18
#define MOTOR2_IN3 5
#define MOTOR2_IN4 17

// Web server
WebServer server(80);

// Motor step sequences
const int stepsPerRevolution = 2048; // Adjust based on your motor
int sequence[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1}
};

// Function to control a motor
void controlMotor(int motorPins[], int steps, int direction) {
  int stepCount = steps > 0 ? steps : -steps;
  for (int i = 0; i < stepCount; i++) {
    for (int step = 0; step < 8; step++) {
      int currentStep = direction == 1 ? step : 7 - step;
      for (int pin = 0; pin < 4; pin++) {
        digitalWrite(motorPins[pin], sequence[currentStep][pin]);
      }
      delayMicroseconds(1000); // Adjust for speed
    }
  }
  // Turn off all pins
  for (int pin = 0; pin < 4; pin++) {
    digitalWrite(motorPins[pin], LOW);
  }
}

// Function to control both motors simultaneously
void controlBothMotors(int motor1Pins[], int motor2Pins[], int steps1, int direction1, int steps2, int direction2) {
  int maxSteps = max(abs(steps1), abs(steps2));
  for (int i = 0; i < maxSteps; i++) {
    int step1 = (i < abs(steps1)) ? (i % 8) : -1; // Step for Motor 1
    int step2 = (i < abs(steps2)) ? (i % 8) : -1; // Step for Motor 2
    
    // Update Motor 1
    if (step1 >= 0) {
      int currentStep1 = direction1 == 1 ? step1 : 7 - step1;
      for (int pin = 0; pin < 4; pin++) {
        digitalWrite(motor1Pins[pin], sequence[currentStep1][pin]);
      }
    }
    
    // Update Motor 2
    if (step2 >= 0) {
      int currentStep2 = direction2 == 1 ? step2 : 7 - step2;
      for (int pin = 0; pin < 4; pin++) {
        digitalWrite(motor2Pins[pin], sequence[currentStep2][pin]);
      }
    }

    delayMicroseconds(1000); // Adjust for speed
  }
  // Turn off all pins for both motors
  for (int pin = 0; pin < 4; pin++) {
    digitalWrite(motor1Pins[pin], LOW);
    digitalWrite(motor2Pins[pin], LOW);
  }
}

// Motor control handler functions
void handleMotor1() {
  int steps = server.arg("steps").toInt();
  int direction = server.arg("direction").toInt();
  int motorPins[] = {MOTOR1_IN1, MOTOR1_IN2, MOTOR1_IN3, MOTOR1_IN4};
  controlMotor(motorPins, steps, direction);
  server.send(200, "text/plain", "Motor 1 control complete");
}

void handleMotor2() {
  int steps = server.arg("steps").toInt();
  int direction = server.arg("direction").toInt();
  int motorPins[] = {MOTOR2_IN1, MOTOR2_IN2, MOTOR2_IN3, MOTOR2_IN4};
  controlMotor(motorPins, steps, direction);
  server.send(200, "text/plain", "Motor 2 control complete");
}

void handleBothMotors() {
  int steps1 = server.arg("steps1").toInt();
  int direction1 = server.arg("direction1").toInt();
  int steps2 = server.arg("steps2").toInt();
  int direction2 = server.arg("direction2").toInt();
  
  int motor1Pins[] = {MOTOR1_IN1, MOTOR1_IN2, MOTOR1_IN3, MOTOR1_IN4};
  int motor2Pins[] = {MOTOR2_IN1, MOTOR2_IN2, MOTOR2_IN3, MOTOR2_IN4};
  
  controlBothMotors(motor1Pins, motor2Pins, steps1, direction1, steps2, direction2);
  server.send(200, "text/plain", "Both motors control complete");
}

void handleStop() {
  // Turn off all pins for both motors
  int motor1Pins[] = {MOTOR1_IN1, MOTOR1_IN2, MOTOR1_IN3, MOTOR1_IN4};
  int motor2Pins[] = {MOTOR2_IN1, MOTOR2_IN2, MOTOR2_IN3, MOTOR2_IN4};
  
  for (int pin = 0; pin < 4; pin++) {
    digitalWrite(motor1Pins[pin], LOW);
    digitalWrite(motor2Pins[pin], LOW);
  }
  server.send(200, "text/plain", "Motors stopped");
}

void setup() {
  // Initialize serial and motors
  Serial.begin(115200);
  pinMode(MOTOR1_IN1, OUTPUT);
  pinMode(MOTOR1_IN2, OUTPUT);
  pinMode(MOTOR1_IN3, OUTPUT);
  pinMode(MOTOR1_IN4, OUTPUT);
  pinMode(MOTOR2_IN1, OUTPUT);
  pinMode(MOTOR2_IN2, OUTPUT);
  pinMode(MOTOR2_IN3, OUTPUT);
  pinMode(MOTOR2_IN4, OUTPUT);
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // Setup web server routes
  server.on("/motor1", handleMotor1);h
  server.on("/motor2", handleMotor2);
  server.on("/both", handleBothMotors);
  server.on("/stop", handleStop);
  
  // Start the server
  server.begin();
  Serial.println("Server started");
}

void loop() {
  server.handleClient();
}
