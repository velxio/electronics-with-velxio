// Blink with delay(): the button is read once per pass of loop()
const int LED = 13;      // blinks
const int LAMP = 12;     // should light while the button is pressed
const int BUTTON = 2;    // reads LOW while pressed

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(LAMP, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
}

void loop() {
  digitalWrite(LED, HIGH);
  delay(500);
  digitalWrite(LED, LOW);
  delay(500);
  digitalWrite(LAMP, digitalRead(BUTTON) == LOW);   // lamp on if pressed
}
