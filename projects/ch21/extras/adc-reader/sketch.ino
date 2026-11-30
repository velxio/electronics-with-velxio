// Reads A0 twice a second and prints the count, the voltage, and the
// time analogRead() took, measured with micros().

void setup() {
  Serial.begin(9600);
}

void loop() {
  unsigned long start = micros();
  int raw = analogRead(A0);              // 0 to 1023
  unsigned long took = micros() - start;
  float volts = raw * 5.0 / 1023.0;      // counts back to volts
  Serial.print(raw);
  Serial.print(" counts = ");
  Serial.print(volts, 3);
  Serial.print(" V, in ");
  Serial.print(took);
  Serial.println(" us");
  delay(500);
}
