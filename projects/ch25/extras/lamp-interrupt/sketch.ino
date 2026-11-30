// Blink with delay(), and a lamp driven by an interrupt
const int LED = 13;      // blinks
const int LAMP = 12;     // lights while the button is pressed
const int BUTTON = 2;    // reads LOW while pressed; pin 2 is INT0

void onButton() {        // the interrupt service routine
  digitalWrite(LAMP, digitalRead(BUTTON) == LOW);
}

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(LAMP, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON), onButton, CHANGE);
}

void loop() {            // the same blocking blink as before
  digitalWrite(LED, HIGH);
  delay(500);
  digitalWrite(LED, LOW);
  delay(500);
}
