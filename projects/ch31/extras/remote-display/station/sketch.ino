// The weather station's main file: the shared readings and the timing.
#include <WiFi.h>
#include <Wire.h>

const char* ssid = "Velxio-GUEST";       // Velxio's open network
const char* password = "";               // an open network has no password
const unsigned long SENSE_MS = 2000;     // read, show, and print
const unsigned long RETRY_MS = 5000;     // look after the network
const unsigned long PUBLISH_MS = 10000;  // publish over MQTT
unsigned long lastSense = 0, lastRetry = 0, lastPublish = 0;
float lux = 0, celsius = 0, hpa = 0;     // the latest readings

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);                    // the I2C bus: SDA, SCL
  sensorsBegin();
  displayBegin();
  WiFi.begin(ssid, password);            // joins in the background
}

void loop() {
  unsigned long now = millis();
  if (now - lastSense >= SENSE_MS) {     // task 1: read and show
    lastSense += SENSE_MS;
    sensorsRead();
    displayShow();
    Serial.printf("%lu ms: %.0f lux, %.1f C, %.2f hPa\n", now, lux, celsius, hpa);
  }
  if (now - lastRetry >= RETRY_MS) {     // task 2: the network
    lastRetry += RETRY_MS;
    webCheck();                          // start the web server once
    mqttCheck();                         // connect to the broker if needed
  }
  if (now - lastPublish >= PUBLISH_MS) { // task 3: publish
    lastPublish += PUBLISH_MS;
    mqttPublish();
  }
  webHandle();                           // task 4: answer a browser
  mqttHandle();                          // task 5: keep MQTT alive
}
