// Messages on the serial monitor
// The Uno says hello once, then sends a numbered message every second.

unsigned long count = 0;    // how many messages we have sent

void setup() {
  pinMode(13, OUTPUT);      // the L LED will mark each message
  Serial.begin(9600);       // start the serial port at 9600 baud
  Serial.println("Hello from the Arduino Uno!");
}

void loop() {
  digitalWrite(13, HIGH);   // LED on while we hand over a message
  Serial.print("Message ");
  Serial.print(count);
  Serial.print(" at ");
  Serial.print(millis());
  Serial.println(" ms");
  digitalWrite(13, LOW);    // LED off: the text is on its way
  count = count + 1;
  delay(1000);              // wait one second
}
