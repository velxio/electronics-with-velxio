// Moving a servo: the knob on A0 sets the angle of the servo on pin 9.
#include <Servo.h>

Servo arm;                    // one servo, on any pin

void setup() {
  Serial.begin(9600);
  arm.attach(9);              // pulses of 544 to 2400 us on pin 9
}

void loop() {
  int raw = analogRead(A0);                // 0 to 1023
  int angle = map(raw, 0, 1023, 0, 180);   // 0 to 180 degrees
  arm.write(angle);
  Serial.print("angle ");
  Serial.print(angle);
  Serial.print("  pulse ");
  Serial.print(arm.readMicroseconds());
  Serial.println(" us");
  delay(100);
}
