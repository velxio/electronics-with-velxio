// The six PWM pins of the Uno at the same value, to compare them on the scope.
void setup() {
  analogWrite(3, 64);
  analogWrite(5, 64);
  analogWrite(6, 64);
  analogWrite(9, 64);
  analogWrite(10, 64);
  analogWrite(11, 64);
}

void loop() {
}
