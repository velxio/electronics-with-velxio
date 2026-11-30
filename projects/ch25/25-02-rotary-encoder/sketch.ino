// KY-040 rotary encoder counted by an interrupt
const int CLK = 2;        // output A; pin 2 is interrupt INT0
const int DT = 3;         // output B
const int SW = 4;         // the shaft's switch, LOW while pressed
volatile int count = 0;   // changed by the interrupt, read by loop()
int shown = 0;            // the last count we printed

void onClk() {            // runs at every rising edge of CLK
  if (digitalRead(DT) == LOW) count++;   // DT still low: clockwise
  else count--;                          // DT already high: counterclockwise
}

void setup() {
  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println("KY-040 ready");
  attachInterrupt(digitalPinToInterrupt(CLK), onClk, RISING);
}

void loop() {
  noInterrupts();         // copy count while the interrupt cannot change it
  int now = count;
  interrupts();
  if (now != shown) {
    shown = now;
    Serial.print("position: ");
    Serial.println(now);
  }
  if (digitalRead(SW) == LOW) {   // a press on the shaft starts again from 0
    noInterrupts();
    count = 0;
    interrupts();
  }
}
