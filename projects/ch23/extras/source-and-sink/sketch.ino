// One pin, two LEDs: D1 lights when pin 12 is HIGH, D2 when it is LOW.

void setup() {
  pinMode(12, OUTPUT);
}

void loop() {
  digitalWrite(12, HIGH);   // the pin sources current into D1
  delay(500);
  digitalWrite(12, LOW);    // the pin sinks current from D2
  delay(500);
}
