#include <ESP32Servo.h>

Servo myServo;  // Create a servo object
int servoPin = 18;  // GPIO pin connected to the servo signal wire
int currentAngle = 90;  // Default angle

void setup() {
  Serial.begin(115200);  // Start serial communication
  myServo.attach(servoPin);  // Attach the servo to the pin
  myServo.write(currentAngle);  // Set the servo to the default position
}

void loop() {
  if (Serial.available() > 0) {
    int angle = Serial.parseInt();  // Read angle from serial input
    while (Serial.available()) Serial.read(); // Clear buffer
    if (angle >= 0 && angle <= 180) {  // Validate the angle
      currentAngle = angle;
      myServo.write(currentAngle);  // Set servo to the specified angle
      Serial.print("Servo angle set to: ");
      Serial.println(currentAngle);
    } else {
      Serial.println("Invalid angle. Enter a value between 0 and 180.");
    }
  }
}
