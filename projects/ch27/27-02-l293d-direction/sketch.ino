// Direction and speed with an L293D. The knob on A0 is a throttle:
// centre = stop, right = forward, left = backward, faster further out.
const int EN = 9;     // L293D EN1: the PWM duty sets the speed
const int IN1 = 7;    // IN1 and IN2 set the direction
const int IN2 = 8;

void setup() {
  Serial.begin(9600);
  pinMode(EN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
}

void loop() {
  int knob = analogRead(A0) - 512;           // -512 to 511
  int speed = min(abs(knob) / 2, 255);       // 0 to 255
  if (speed < 10) speed = 0;                 // a dead band at the centre
  bool forward = knob > 0;
  digitalWrite(IN1, speed > 0 && forward);   // forward:  IN1 high, IN2 low
  digitalWrite(IN2, speed > 0 && !forward);  // backward: IN1 low, IN2 high
  analogWrite(EN, speed);                    // EN low: the motor coasts
  Serial.print(speed == 0 ? "stop " : forward ? "forward " : "backward ");
  Serial.println(speed);
  delay(100);
}
