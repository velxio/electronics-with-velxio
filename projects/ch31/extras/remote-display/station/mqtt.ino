// MQTT: publishes each reading to a public broker, and a status with a last will.
#include <PubSubClient.h>

#define CODE "ab12"                        // change ab12 to a code of your own
#define ROOT "velxio-book/" CODE           // the start of every topic
WiFiClient net;                            // the TCP connection
PubSubClient mqtt(net);                    // MQTT on top of it

void mqttCheck() {                         // every RETRY_MS
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setSocketTimeout(2);                // wait 2 s at most, not 15
  if (mqtt.connect("velxio-" CODE "-station",              // the client ID
                   ROOT "/status", 1, true, "offline")) {   // the last will
    mqtt.publish(ROOT "/status", "online", true);
    Serial.println("MQTT: connected");
  } else {
    Serial.printf("MQTT: failed, state %d\n", mqtt.state());
  }
}

void publishValue(const char* name, float value, int decimals) {
  String topic = String(ROOT "/weather/") + name;
  String text = String(value, decimals);
  mqtt.publish(topic.c_str(), text.c_str(), true);   // true: retained
  Serial.printf("  %s %s\n", topic.c_str(), text.c_str());
}

void mqttPublish() {                       // every PUBLISH_MS
  if (!mqtt.connected()) return;
  publishValue("temperature", celsius, 1);
  publishValue("light", lux, 0);
  publishValue("pressure", hpa, 2);
}

void mqttHandle() {                        // every pass of loop()
  if (mqtt.connected()) mqtt.loop();       // keep-alive, incoming messages
}
