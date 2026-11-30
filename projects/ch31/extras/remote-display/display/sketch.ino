// Remote display: a second ESP32 shows the station's readings, from the broker.
#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_SSD1306.h>
#define CODE "ab12"                      // the code of the station to follow
#define ROOT "velxio-book/" CODE

WiFiClient net;
PubSubClient mqtt(net);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
String reading[4] = {"--", "--", "--", "--"};
const char* NAME[4] = {"/status", "/temperature", "/light", "/pressure"};
unsigned long lastTry = 0;

void onMessage(char* topic, byte* payload, unsigned int length) {
  String value;
  for (unsigned int i = 0; i < length; i++) value += (char)payload[i];
  for (int k = 0; k < 4; k++) if (String(topic).endsWith(NAME[k])) reading[k] = value;
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.printf("%s %s\n\n%s C\n%s lux\n%s hPa", CODE, reading[0].c_str(),
              reading[1].c_str(), reading[2].c_str(), reading[3].c_str());
  oled.display();
}

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);  // starts the I2C bus too
  oled.setTextColor(SSD1306_WHITE);
  WiFi.begin("Velxio-GUEST");              // Velxio's open network
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setCallback(onMessage);             // called for every message
}

void loop() {
  bool due = millis() - lastTry >= 5000;   // retry every 5 s, no delay()
  if (!mqtt.connected() && WiFi.status() == WL_CONNECTED && due) {
    lastTry = millis();
    if (mqtt.connect("velxio-" CODE "-display")) mqtt.subscribe(ROOT "/#");
  }
  mqtt.loop();
}
