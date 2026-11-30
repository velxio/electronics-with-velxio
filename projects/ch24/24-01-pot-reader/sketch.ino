// Reading a potentiometer
// Prints the count of A0, the voltage it stands for, and how far the
// knob is turned, five times a second.

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(A0);                 // 0 to 1023
  float volts = raw * 5.0 / 1023.0;         // the wiper's voltage
  int percent = map(raw, 0, 1023, 0, 100);  // the knob's position
  Serial.print(raw);
  Serial.print(" counts  ");
  Serial.print(volts, 3);
  Serial.print(" V  ");
  Serial.print(percent);
  Serial.println(" %");
  delay(200);
}
