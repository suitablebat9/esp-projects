#define RC_PIN 15  // Change to the GPIO you're using

void setup() {
  Serial.begin(115200);
  pinMode(RC_PIN, INPUT);
}

void loop() {
  // Read the pulse width of the incoming PWM signal
  uint32_t pulseWidth = pulseIn(RC_PIN, HIGH, 25000); // timeout = 25ms (for 40Hz signal)

  if (pulseWidth > 500 && pulseWidth < 2500) {
    Serial.print("Pulse width: ");
    Serial.print(pulseWidth);
    Serial.println(" us");
  } else {
    Serial.println("No signal or out of range");
  }

  delay(100); // Adjust delay for smoother output if needed
}
