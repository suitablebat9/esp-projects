#define RC1_PIN 10     // RC Channel 1 (e.g. ignition)
#define RC2_PIN 9     // RC Channel 2 (e.g. starter)

#define RELAY1_PIN 8  // Relay 1 output
#define RELAY2_PIN 20  // Relay 2 output

#define THRESHOLD_ON 1700  // Adjust to match your transmitter
#define THRESHOLD_OFF 1300

void setup() {
  Serial.begin(115200);

  pinMode(RC1_PIN, INPUT);
  pinMode(RC2_PIN, INPUT);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);

  digitalWrite(RELAY1_PIN, LOW);
  digitalWrite(RELAY2_PIN, LOW);
}

void loop() {
  uint32_t pulse1 = pulseIn(RC1_PIN, HIGH, 25000);  // Read channel 1
  uint32_t pulse2 = pulseIn(RC2_PIN, HIGH, 25000);  // Read channel 2

  delay(10); // Prevent watchdog reset

  // Relay 1 control (Ignition)
  if (pulse1 > THRESHOLD_ON && pulse1 < 2500) {
    digitalWrite(RELAY1_PIN, LOW);  // Turn on relay 1
  } else if (pulse1 < THRESHOLD_OFF && pulse1 > 500) {
    digitalWrite(RELAY1_PIN, HIGH);   // Turn off relay 1
  }

  // Relay 2 control (Starter)
  if (pulse2 > THRESHOLD_ON && pulse2 < 2500) {
    digitalWrite(RELAY2_PIN, LOW);  // Turn on relay 2
  } else if (pulse2 < THRESHOLD_OFF && pulse2 > 500) {
    digitalWrite(RELAY2_PIN, HIGH);   // Turn off relay 2
  }

  // Debug output
  Serial.print("RC1: ");
  Serial.print(pulse1);
  Serial.print(" | Relay1: ");
  Serial.print(digitalRead(RELAY1_PIN) ? "ON" : "OFF");

  Serial.print(" || RC2: ");
  Serial.print(pulse2);
  Serial.print(" | Relay2: ");
  Serial.println(digitalRead(RELAY2_PIN) ? "ON" : "OFF");

  delay(50);
}
