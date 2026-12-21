void setup() {
  Serial.begin(115200);
  pinMode(A1, INPUT);         // ADC
}

void loop() {
  uint32_t Vbatt = 0;
  for(int i = 0; i < 128; i++) {
    Vbatt = Vbatt + analogReadMilliVolts(A1); // ADC with correction   
  }
  const float R1 = 6759; // Resistor 1 value
  const float R2 = 1965; // Resistor 2 value
  float Mult = (R2+R1)/R2;
  float Vbattf = Mult * Vbatt / 128 / 1000.0 + .07;     // attenuation ratio 1/2, mV --> V
  Serial.println(Vbattf, 3);
  delay(1000);
}