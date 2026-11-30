// I2C bus scanner, adapted from the gallery's "I2C Scanner (TWI)".
// Probes every address from 1 to 126 and lists those that answer.

#include <Wire.h>

void scan() {
  Serial.println("Scanning...");
  int devicesFound = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);          // START, address, write bit
    byte error = Wire.endTransmission();   // STOP; 0 means ACK
    if (error == 0) {
      Serial.print("  Device found at 0x");
      if (addr < 16) Serial.print("0");
      Serial.print(addr, HEX);
      switch (addr) {                      // a guess from the address
        case 0x27: Serial.print("  (PCF8574 LCD backpack)"); break;
        case 0x3C: Serial.print("  (SSD1306 OLED)"); break;
        case 0x76: Serial.print("  (BME280 sensor)"); break;
        case 0x77: Serial.print("  (BMP180/BMP280)"); break;
      }
      Serial.println();
      devicesFound++;
    }
  }
  Serial.print("Scan complete. ");
  Serial.print(devicesFound);
  Serial.println(" device(s) found.");
}

void setup() {
  Wire.begin();
  Serial.begin(9600);
  scan();
}

void loop() {
  delay(10000);                            // rescan every 10 seconds
  scan();
}
