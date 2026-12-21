#define RC_PIN 13 //RC PWM In

#define RPWM_PIN 12 //BTS7960 Right PWM Pin
#define LPWM_PIN 22 //BTS7960 Left PWM Pin

#define POT_PIN 34 //Steering Potentiometer Pin

#define LEFT_ADC   0
#define RIGHT_ADC  4096

#define CENTER_TOLERANCE_DEG 10 //Degree of tolerance from center
#define FULL_ANGLE_LEFT     -45 //Angle of full left
#define FULL_ANGLE_RIGHT     45 //Angle of full right

#define CENTER_PWM_LOW 1300
#define CENTER_PWM_HIGH 1700

void setup() {
  Serial.begin(115200);

  pinMode(RC_PIN, INPUT);
  pinMode(RPWM_PIN, OUTPUT);
  pinMode(LPWM_PIN, OUTPUT);
}

void loop() {
  uint32_t pulseWidth = pulseIn(RC_PIN, HIGH, 20000); // 20ms timeout
  delay(10); // prevent WDT reset

  int adc = analogRead(POT_PIN);
  int angle = map(adc, LEFT_ADC, RIGHT_ADC, FULL_ANGLE_LEFT, FULL_ANGLE_RIGHT);

  String position;
  if (angle <= FULL_ANGLE_LEFT + CENTER_TOLERANCE_DEG) position = "FULL LEFT";
  else if (angle >= FULL_ANGLE_RIGHT - CENTER_TOLERANCE_DEG) position = "FULL RIGHT";
  else if (abs(angle) <= CENTER_TOLERANCE_DEG) position = "CENTERED";
  else position = "TURNING";

  Serial.print("RC Pulse: "); Serial.print(pulseWidth);
  Serial.print(" | ADC: "); Serial.print(adc);
  Serial.print(" | Angle: "); Serial.print(angle);
  Serial.print("° | Position: "); Serial.println(position);

  // Control logic
  if (pulseWidth > CENTER_PWM_HIGH && pulseWidth < 2500) {
    // Steer right
    digitalWrite(RPWM_PIN, HIGH);
    digitalWrite(LPWM_PIN, LOW);
  }
  else if (pulseWidth < CENTER_PWM_LOW && pulseWidth > 500) {
    // Steer left
    digitalWrite(RPWM_PIN, LOW);
    digitalWrite(LPWM_PIN, HIGH);
  }
  else {
    // Center mode: auto-center if not already centered
    if (angle > CENTER_TOLERANCE_DEG) {
      // Steering is right, pull left
      digitalWrite(RPWM_PIN, LOW);
      digitalWrite(LPWM_PIN, HIGH);
    }
    else if (angle < -CENTER_TOLERANCE_DEG) {
      // Steering is left, pull right
      digitalWrite(RPWM_PIN, HIGH);
      digitalWrite(LPWM_PIN, LOW);
    }
    else {
      // Already centered
      digitalWrite(RPWM_PIN, LOW);
      digitalWrite(LPWM_PIN, LOW);
    }
  }

  delay(50);
}
