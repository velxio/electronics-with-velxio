// Measuring a capacitor's charge with the ADC: pin 8 charges C1 through
// R1, A0 reads C1 nonstop, and every 25 ms the program prints a line.
const int CHARGE_PIN = 8;
const float R1 = 10000.0;          // ohms
const int TAU_COUNT = 647;         // 63.2 % of 1023: one time constant
unsigned long start;               // micros() when the charge began
unsigned long next = 0;            // when to print the next line, in us
unsigned long tau = 0;             // when the count reached TAU_COUNT, in us

void setup() {
  Serial.begin(9600);
  pinMode(CHARGE_PIN, OUTPUT);
  digitalWrite(CHARGE_PIN, LOW);   // empty C1 first
  delay(1000);
  Serial.println("ms  count  volts");
  digitalWrite(CHARGE_PIN, HIGH);  // and charge it
  start = micros();
}

void loop() {
  if (next > 500000UL) return;     // after 500 ms, stop
  int raw = analogRead(A0);
  unsigned long t = micros() - start;
  if (tau == 0 && raw >= TAU_COUNT) tau = t;
  if (t < next) return;
  Serial.print(t / 1000);
  Serial.print("  ");
  Serial.print(raw);
  Serial.print("  ");
  Serial.println(raw * 5.0 / 1023.0, 3);
  next += 25000UL;
  if (next > 500000UL) {
    Serial.print("tau = ");
    Serial.print(tau / 1000.0, 1);
    Serial.print(" ms, so C1 = ");
    Serial.print(tau / R1, 2);     // microseconds / ohms = microfarads
    Serial.println(" uF");
  }
}
