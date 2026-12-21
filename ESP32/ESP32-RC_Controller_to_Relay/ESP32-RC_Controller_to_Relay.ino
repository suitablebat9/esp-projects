#define RC_PIN 10       // RC signal input pin
#define RELAY_PIN 21    // Output pin to relay module

void setup() {
  Serial.begin(115200);
  pinMode(RC_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Start with relay off
}

void loop() {
  uint32_t pulseWidth = pulseIn(RC_PIN, HIGH, 25000); // Read RC PWM signal

  if (pulseWidth > 1800 && pulseWidth < 2500) {
    // Turn relay OFF
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Relay ON");
  } else {
    // Turn relay ON
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Relay OFF");
  }

  delay(100);  // Adjust for responsiveness
}
