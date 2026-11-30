// The light module read with two references: 5 V and the internal 1.1 V.
// After each change of reference, the first reading is thrown away.

int readWith(uint8_t reference) {
  analogReference(reference);
  analogRead(A0);
  delay(10);
  return analogRead(A0);
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  int with5V = readWith(DEFAULT);
  int with1V1 = readWith(INTERNAL);
  Serial.print(with5V);
  Serial.print(" counts with 5 V, ");
  Serial.print(with1V1);
  Serial.println(" counts with 1.1 V");
  delay(500);
}
