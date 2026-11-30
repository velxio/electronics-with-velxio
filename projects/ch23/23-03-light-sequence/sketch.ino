// 8-LED light sequence on the Arduino Uno
// Adapted from the gallery's Mega example: the same pins, 2 to 9.

const int LEDS[] = {2, 3, 4, 5, 6, 7, 8, 9};
const int N = 8;
const int STEP_MS = 80;

void setup() {
  for (int i = 0; i < N; i++) {
    pinMode(LEDS[i], OUTPUT);
  }
  Serial.begin(9600);
  Serial.println("Uno LED chase ready!");
}

void loop() {
  // Chase forward
  for (int i = 0; i < N; i++) {
    digitalWrite(LEDS[i], HIGH);
    delay(STEP_MS);
    digitalWrite(LEDS[i], LOW);
  }
  // Chase backward
  for (int i = N - 2; i > 0; i--) {
    digitalWrite(LEDS[i], HIGH);
    delay(STEP_MS);
    digitalWrite(LEDS[i], LOW);
  }
}
