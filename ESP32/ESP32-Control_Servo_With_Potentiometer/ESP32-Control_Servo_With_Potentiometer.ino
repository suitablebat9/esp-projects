#include <ESP32Servo.h>

const int servoPin = 10;      // Servo control pin
const int potPin = 2;        // Potentiometer analog input pin

Servo myServo;

void setup() {
  Serial.begin(115200);
  myServo.setPeriodHertz(50);         // Standard servo frequency (50Hz)
  myServo.attach(servoPin, 500, 2500); // Attach servo with min/max pulse width
}

void loop() {
  int potValue = analogRead(potPin); // Read potentiometer (0-4095)
  
  // Map the analog value to microseconds between 500us and 2500us
  int pulseWidth = map(potValue, 0, 4095, 500, 2500);

  myServo.writeMicroseconds(pulseWidth); // Send signal to servo
  
  // Optional: print for debugging
  Serial.print("Pot: ");
  Serial.print(potValue);
  Serial.print(" -> Pulse Width: ");
  Serial.println(pulseWidth);

  delay(20); // Small delay to avoid jitter
}
