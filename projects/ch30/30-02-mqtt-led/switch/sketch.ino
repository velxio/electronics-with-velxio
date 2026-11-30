// The switch board: a pushbutton on GPIO 18 works as a light switch.
#include <WiFi.h>
#include <PubSubClient.h>
#define CODE "ab12"                 // the same code on both boards
#define ROOT "velxio-book/" CODE
const int BUTTON = 18;
WiFiClient net;
PubSubClient mqtt(net);
bool lightOn = false;               // the light's state, as it last reported
int lastLevel = HIGH;               // released: the pull-up holds the pin high

void onState(char* topic, byte* payload, unsigned int length) {
  lightOn = String(payload, length) == "on";   // the light board's report
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON, INPUT_PULLUP);
  WiFi.begin("Velxio-GUEST");       // Velxio's open network
  while (WiFi.status() != WL_CONNECTED) delay(300);
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setCallback(onState);        // runs for every message received
}

void loop() {
  if (!mqtt.connected()) {
    if (mqtt.connect("velxio-" CODE "-switch"))      // the client ID
      mqtt.subscribe(ROOT "/led/state");             // the light's report
    Serial.printf("MQTT: state %d\n", mqtt.state());
    if (!mqtt.connected()) delay(2000);
  }
  mqtt.loop();
  int level = digitalRead(BUTTON);
  if (level == LOW && lastLevel == HIGH) {         // a press: high to low
    mqtt.publish(ROOT "/led/set", lightOn ? "off" : "on");  // the opposite
    Serial.printf("TX %s\n", lightOn ? "off" : "on");
  }
  lastLevel = level;
  delay(20);                        // one look every 20 ms ignores bounce
}
