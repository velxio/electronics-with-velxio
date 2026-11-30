// Two ADC channels: potentiometers on GPIO 34 and 35, read with
// 12 bits. Prints each count and the voltage it stands for.

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);            // counts from 0 to 4095
}

void loop() {
  int ch1 = analogRead(34);            // P1's wiper
  int ch2 = analogRead(35);            // P2's wiper
  float v1 = ch1 * 3.3 / 4095.0;       // the count back in volts
  float v2 = ch2 * 3.3 / 4095.0;
  Serial.printf("CH1=%4d %.3fV  CH2=%4d %.3fV\n", ch1, v1, ch2, v2);
  delay(500);
}
