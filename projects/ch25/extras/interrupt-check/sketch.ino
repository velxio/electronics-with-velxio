// Emulator check: INT0 (pin 2, FALLING), INT1 (pin 3, RISING), PCINT20 (pin 4)
void onInt0() { digitalWrite(13, !digitalRead(13)); }
void onInt1() { digitalWrite(12, !digitalRead(12)); }
ISR(PCINT2_vect) { PORTB ^= _BV(PB3); }   // pin 11 toggles on any change of pin 4

void setup() {
  pinMode(13, OUTPUT); pinMode(12, OUTPUT); pinMode(11, OUTPUT);
  pinMode(2, INPUT_PULLUP); pinMode(3, INPUT_PULLUP); pinMode(4, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), onInt0, FALLING);
  attachInterrupt(digitalPinToInterrupt(3), onInt1, RISING);
  PCICR |= _BV(PCIE2);
  PCMSK2 |= _BV(PCINT20);
}

void loop() { delay(1000); }
