// How much current can a pin deliver?
// Pins 9 and 10 go HIGH and stay there: the circuit sets the current.

void setup() {
  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  digitalWrite(9, HIGH);    // feeds R1 through ammeter A1
  digitalWrite(10, HIGH);   // feeds three LEDs through ammeter A2
}

void loop() {
}
