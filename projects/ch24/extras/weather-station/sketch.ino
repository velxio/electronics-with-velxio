// Weather station, step 1: light on A0 and temperature on A1.
// L1 is the light module, whose count falls as the light rises; T1 is the NTC module.

const float BETA = 3950.0;  // the NTC's beta constant, in kelvins
const float T0 = 298.15;    // 25 degrees Celsius, in kelvins
const int DARK = 1013;      // light count at 0 lux, measured once
const int BRIGHT = 88;      // light count at 1000 lux, measured once

void setup() {
  Serial.begin(9600);
}

void loop() {
  int light = analogRead(A0);
  int raw = analogRead(A1);
  // DARK is the larger count, so map() runs backward: 0 % dark, 100 % bright.
  int level = constrain(map(light, DARK, BRIGHT, 0, 100), 0, 100);
  float ratio = raw / (1023.0 - raw);   // R_NTC / 10 kOhm
  float kelvin = 1.0 / (1.0 / T0 + log(ratio) / BETA);
  Serial.print("light ");
  Serial.print(light);
  Serial.print(" (");
  Serial.print(level);
  Serial.print(" %)  temperature ");
  Serial.print(kelvin - 273.15, 1);
  Serial.println(" C");
  delay(1000);
}
