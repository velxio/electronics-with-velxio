// The light board: an LED on GPIO 4 obeys "on" and "off" over MQTT.
#include <WiFi.h>
#include <PubSubClient.h>
#define CODE "ab12"                 // the same code on both boards
#define ROOT "velxio-book/" CODE
const int LED = 4;
WiFiClient net;
PubSubClient mqtt(net);
bool ledOn = false;                 // the state the LED must show

void report() { mqtt.publish(ROOT "/led/state", ledOn ? "on" : "off", true); }

void onMessage(char* topic, byte* payload, unsigned int length) {
  String cmd(payload, length);      // a copy of the payload, as text
  cmd.trim();                       // without spaces or line ends
  Serial.printf("RX [%s] %s\n", topic, cmd.c_str());
  if (cmd == "on") ledOn = true;
  if (cmd == "off") ledOn = false;  // anything else changes nothing
  digitalWrite(LED, ledOn);
  report();                         // the state answers every command
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  WiFi.begin("Velxio-GUEST");       // Velxio's open network
  while (WiFi.status() != WL_CONNECTED) delay(300);
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setCallback(onMessage);      // runs for every message received
}

void loop() {
  if (!mqtt.connected()) {
    if (mqtt.connect("velxio-" CODE "-light"))       // the client ID
      mqtt.subscribe(ROOT "/led/set", 1);            // QoS 1
    Serial.printf("MQTT: state %d\n", mqtt.state());
    if (mqtt.connected()) report(); else delay(2000);
  }
  mqtt.loop();                      // delivers messages, keeps the link alive
}
