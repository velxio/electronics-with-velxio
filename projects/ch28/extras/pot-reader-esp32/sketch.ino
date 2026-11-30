// Reading a potentiometer: chapter 24's program, ported to the ESP32.
// The knob is on GPIO 34, fed from 3V3, and read with 12 bits.

void setup() {
  Serial.begin(115200);
}

void loop() {
  int raw = analogRead(34);                 // 0 to 4095
  float volts = raw * 3.3 / 4095.0;         // the wiper's voltage
  int percent = map(raw, 0, 4095, 0, 100);  // the knob's position
  Serial.print(raw);
  Serial.print(" counts  ");
  Serial.print(volts, 3);
  Serial.print(" V  ");
  Serial.print(percent);
  Serial.println(" %");
  delay(200);
}
