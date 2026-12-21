#define RC_PIN 10

#define RPWM_PIN 8
#define LPWM_PIN 9

void setup() {
  Serial.begin(115200);

  pinMode(RC_PIN, INPUT);
  pinMode(RPWM_PIN, OUTPUT);
  pinMode(LPWM_PIN, OUTPUT);

  digitalWrite(RPWM_PIN, LOW);
  digitalWrite(LPWM_PIN, LOW);
}

void loop() {
  uint32_t pulseWidth = pulseIn(RC_PIN, HIGH, 25000); // 25ms timeout max

  Serial.print("Pulse: ");
  Serial.println(pulseWidth);

  if (pulseWidth > 1700 && pulseWidth < 2500) {
    // Extend actuator
    digitalWrite(RPWM_PIN, HIGH);
    digitalWrite(LPWM_PIN, LOW);
  }
  else if (pulseWidth < 1300 && pulseWidth > 500) {
    // Retract actuator
    digitalWrite(RPWM_PIN, LOW);
    digitalWrite(LPWM_PIN, HIGH);
  }
  else {
    // Idle - stop
    digitalWrite(RPWM_PIN, LOW);
    digitalWrite(LPWM_PIN, LOW);
  }

  delay(50);
}
