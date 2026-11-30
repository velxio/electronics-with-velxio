// Connecting to a network, adapted from the gallery's "ESP32 WiFi Connect".
// Joins Velxio's open network and prints what the network gave the board.
#include <WiFi.h>

const char* ssid = "Velxio-GUEST";   // the network's name (SSID)
const char* password = "";           // an open network has no password
unsigned long last = 0;              // when we last checked the link

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);        // look for the network and join it
  Serial.print("Status:");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.printf(" %d", WiFi.status());  // 6: joining; 0: waiting for an IP
    delay(250);
  }
  Serial.println(" 3 (connected)");
  Serial.printf("Network %s, channel %d, %d dBm\n", WiFi.SSID().c_str(),
                (int)WiFi.channel(), (int)WiFi.RSSI());
  Serial.printf("Access point (BSSID) %s\n", WiFi.BSSIDstr().c_str());
  Serial.printf("This board (MAC)     %s\n", WiFi.macAddress().c_str());
  Serial.print("IP address  "); Serial.println(WiFi.localIP());
  Serial.print("Subnet mask "); Serial.println(WiFi.subnetMask());
  Serial.print("Gateway     "); Serial.println(WiFi.gatewayIP());
  Serial.print("DNS server  "); Serial.println(WiFi.dnsIP());
}

void loop() {
  if (millis() - last >= 5000) {     // every 5 s, without delay()
    last = millis();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.printf("Still connected: %d dBm\n", (int)WiFi.RSSI());
    } else {
      Serial.println("Link lost: reconnecting...");
      WiFi.reconnect();
    }
  }
}
