// Arduino as a DAC: PWM through an RC low-pass filter and an op-amp buffer.
// Pin 9 makes PWM; R1/C1 average it into a DC voltage; the LM358 wired as a
// voltage follower copies that voltage without loading the filter; A0 reads
// it back so you can compare what you asked for with what you got. At 255
// the reading stops near 4 V: an LM358 on a 5 V supply cannot drive its output
// all the way up to 5 V.

const int PWM_PIN = 9;
const int SENSE_PIN = A0;
const int steps[] = {0, 64, 128, 192, 255};

void setup() {
  Serial.begin(115200);
  pinMode(PWM_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; i < 5; i++) {
    analogWrite(PWM_PIN, steps[i]);
    delay(2500);                       // the filter settles in 5 x RC = 0.5 s
    float expected = steps[i] * 5.0 / 255.0;
    float measured = analogRead(SENSE_PIN) * 5.0 / 1023.0;
    Serial.print("PWM ");
    Serial.print(steps[i]);
    Serial.print("  expected ");
    Serial.print(expected, 2);
    Serial.print(" V  measured ");
    Serial.print(measured, 2);
    Serial.println(" V");
  }
}
