// One character, again and again: look at its frame on pin 1 (TX).

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.write('H');   // one byte: 0x48, 01001000 in binary
  delay(10);
}
