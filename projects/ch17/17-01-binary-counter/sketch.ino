// 4-bit binary counter on LEDs
int count = 0;
void setup() { for(int i=2;i<=5;i++) pinMode(i,OUTPUT); }
void loop() {
  for(int i=0;i<4;i++) digitalWrite(i+2, (count>>i)&1);
  count = (count+1) % 16;
  delay(500);
}
