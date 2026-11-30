// A pushbutton toggles an LED: each press turns it on or off.
// No debouncing: every change of pin 2 from HIGH to LOW counts.

const int BUTTON_PIN = 2;
const int LED_PIN = 13;

int lastReading = HIGH;   // pin 2 in the previous pass of loop()
int presses = 0;          // the presses counted so far
bool ledOn = false;       // the LED's state: true is on

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int reading = digitalRead(BUTTON_PIN);
  if (reading == LOW && lastReading == HIGH) {   // a falling edge
    presses = presses + 1;
    ledOn = !ledOn;                              // swap on and off
    digitalWrite(LED_PIN, ledOn);
    Serial.println(presses);
  }
  lastReading = reading;
}
