// Display: a 128 x 64 OLED (SSD1306) on the I2C bus, at address 0x3C.
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);  // -1: no reset pin
bool oledOk = false;

void displayBegin() {
  oledOk = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!oledOk) Serial.println("No OLED at 0x3C: check SDA and SCL");
}

void displayShow() {
  if (!oledOk) return;
  oled.clearDisplay();                   // draw in the ESP32's own memory
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(2);                   // 12 x 16 pixels per character
  oled.setCursor(0, 0);
  oled.printf("%.1f C", celsius);
  oled.setTextSize(1);                   // 6 x 8 pixels per character
  oled.setCursor(0, 24);
  oled.printf("Light    %7.0f lux\n", lux);
  oled.printf("Pressure %7.2f hPa\n", hpa);
  oled.setCursor(0, 56);
  if (WiFi.status() == WL_CONNECTED) oled.print(WiFi.localIP());
  else oled.print("Wi-Fi: joining...");
  oled.display();                        // send the picture: 1024 bytes
}
