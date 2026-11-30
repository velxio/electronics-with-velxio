// A pushbutton toggles an LED, debounced in software.
// A new level on pin 2 counts only after it has held for 20 ms.

const int BUTTON_PIN = 2;
const int LED_PIN = 13;
const unsigned long DEBOUNCE_MS = 20;

int lastReading = HIGH;        // pin 2 in the previous pass of loop()
int buttonState = HIGH;        // the accepted, debounced level
unsigned long lastChange = 0;  // millis() when the reading last changed
int presses = 0;
bool ledOn = false;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastReading) {        // it moved: restart the clock
    lastChange = millis();
    lastReading = reading;
  }
  if (millis() - lastChange >= DEBOUNCE_MS && reading != buttonState) {
    buttonState = reading;             // steady for 20 ms: accept it
    if (buttonState == LOW) {          // a new press
      presses = presses + 1;
      ledOn = !ledOn;
      digitalWrite(LED_PIN, ledOn);
      Serial.println(presses);
    }
  }
}
