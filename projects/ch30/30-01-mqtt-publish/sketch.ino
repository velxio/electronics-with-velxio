// Weather station over MQTT: every 10 s it publishes the BMP280's readings,
// and a status that the broker turns to "offline" if the board vanishes.
#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_BMP280.h>
#define CODE "ab12"                 // change ab12 to a code of your own
#define ROOT "velxio-book/" CODE    // the start of every topic
WiFiClient net;
PubSubClient mqtt(net);
Adafruit_BMP280 bmp;
unsigned long last = 0;             // when the last reading went out

void setup() {
  Serial.begin(115200);
  bmp.begin(0x76);                  // the BMP280, at address 0x76
  WiFi.begin("Velxio-GUEST");       // Velxio's open network
  while (WiFi.status() != WL_CONNECTED) delay(300);
  Serial.println("WiFi: " + WiFi.localIP().toString());
  mqtt.setServer("broker.hivemq.com", 1883);   // a public test broker
}

void loop() {
  if (!mqtt.connected()) {
    if (mqtt.connect("velxio-" CODE "-station",           // the client ID
                     ROOT "/status", 1, true, "offline"))  // the last will
      mqtt.publish(ROOT "/status", "online", true);        // retained
    Serial.printf("MQTT: state %d\n", mqtt.state());
    if (!mqtt.connected()) delay(2000);
  }
  mqtt.loop();                      // keep-alive, and anything incoming
  if (millis() - last < 10000 || !mqtt.connected()) return;
  last = millis();
  String t = String(bmp.readTemperature(), 2);
  String p = String(bmp.readPressure() / 100.0, 2);
  String json = "{\"t\":" + t + ",\"p\":" + p + "}";
  mqtt.publish(ROOT "/weather/temperature", t.c_str(), true);
  mqtt.publish(ROOT "/weather/pressure", p.c_str(), true);
  mqtt.publish(ROOT "/weather/json", json.c_str());
  Serial.println("TX " + json);
}
