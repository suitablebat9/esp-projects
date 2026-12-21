#include <Wire.h>
#include <AS5600.h>

AS5600 encoder;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22); // SDA = GPIO 21, SCL = GPIO 22

  if (!encoder.begin()) {
    Serial.println("AS5600 not detected. Check wiring!");
    while (1);
  }

  Serial.println("AS5600 initialized.");
}

void loop() {
  uint16_t rawAngle = encoder.readAngle();  // 0 to 4095
  float degrees = rawAngle * 360.0 / 4096.0;

  Serial.print("Raw angle: ");
  Serial.print(rawAngle);
  Serial.print("\tDegrees: ");
  Serial.println(degrees, 2);

  delay(200);
}
