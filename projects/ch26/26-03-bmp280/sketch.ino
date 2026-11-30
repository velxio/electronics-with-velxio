// Weather station: a BMP280 sensor and an LCD share the I2C bus.
// Every 2 s it reads temperature and pressure and shows them
// on the LCD and on the serial monitor.

#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <LiquidCrystal_I2C.h>

Adafruit_BMP280 bmp;                   // the sensor, at address 0x76
LiquidCrystal_I2C lcd(0x27, 16, 2);    // the LCD's backpack, at 0x27

void setup() {
  Serial.begin(9600);
  lcd.init();                          // starts the I2C bus too
  lcd.backlight();
  if (!bmp.begin(0x76)) {              // reads the chip ID: 0x58
    Serial.println("No BMP280 at 0x76: check SDA and SCL.");
    lcd.print("No BMP280!");
    while (true) {}                    // stop here
  }
}

void loop() {
  float t = bmp.readTemperature();       // degrees Celsius
  float p = bmp.readPressure() / 100.0;  // pascals to hectopascals
  float h = bmp.readAltitude(1013.25);   // meters, from sea-level pressure
  Serial.print(t, 2);
  Serial.print(" C, ");
  Serial.print(p, 2);
  Serial.print(" hPa, ");
  Serial.print(h, 1);
  Serial.println(" m");
  lcd.setCursor(0, 0);                   // column 0, row 0
  lcd.print("T: " + String(t, 2) + " C  ");
  lcd.setCursor(0, 1);
  lcd.print("P: " + String(p, 2) + " hPa ");
  delay(2000);
}
