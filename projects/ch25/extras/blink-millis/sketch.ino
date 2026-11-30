// Three tasks without delay(): a blink, a message, and a lamp
const int LED = 13, LAMP = 12, BUTTON = 2;
const unsigned long BLINK_MS = 500;     // half a period of the blink
const unsigned long REPORT_MS = 1000;   // one message per second
unsigned long lastBlink = 0;            // when the blink was last due
unsigned long lastReport = 0;           // when the message was last due
unsigned long count = 0;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(LAMP, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  unsigned long now = millis();
  if (now - lastBlink >= BLINK_MS) {    // task 1: toggle the LED
    lastBlink += BLINK_MS;
    digitalWrite(LED, !digitalRead(LED));
  }
  if (now - lastReport >= REPORT_MS) {  // task 2: send a message
    lastReport += REPORT_MS;
    Serial.print("Message ");
    Serial.print(count);
    Serial.print(" at ");
    Serial.print(now);
    Serial.println(" ms");
    count = count + 1;
  }
  digitalWrite(LAMP, digitalRead(BUTTON) == LOW);   // task 3: the lamp
}
