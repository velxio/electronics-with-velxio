// Temperature-controlled fan: the shape of a thousand real projects.
//
// The MOSFET does the switching -- an Arduino pin can source about 20 mA and
// a motor wants far more, so the gate goes to the pin and the motor to the
// drain.
#define GATE 9

void setup() {
  Serial.begin(115200);
  pinMode(GATE, OUTPUT);
}

void loop() {
  // Stand in for a sensor until you wire one: sweep up, then back down.
  for (int duty = 0; duty <= 255; duty += 15) {
    analogWrite(GATE, duty);
    Serial.print("duty ");
    Serial.print(duty);
    Serial.print("  ->  ");
    Serial.print(map(duty, 0, 255, 0, 100));
    Serial.println("%");
    delay(400);
  }
  for (int duty = 255; duty >= 0; duty -= 15) {
    analogWrite(GATE, duty);
    delay(400);
  }

  // Below a certain duty a real motor will not start at all, only hum. Try
  // analogWrite(GATE, 20) and watch how long it takes to get going.
  analogWrite(GATE, 0);
  delay(1500);
}
