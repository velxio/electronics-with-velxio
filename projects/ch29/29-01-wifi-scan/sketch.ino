// Scanning for Wi-Fi networks, adapted from the gallery's "ESP32 WiFi Scan".
// Lists every network the radio hears, then scans again every 10 seconds.
#include <WiFi.h>

unsigned long last = 0;          // when the last scan started

void scan() {
  Serial.println("Scanning...");
  unsigned long t0 = millis();
  int n = WiFi.scanNetworks();   // listens on one channel after another
  Serial.printf("%d networks in %lu ms\n", n, millis() - t0);
  Serial.println(" #  SSID                ch  RSSI  security");
  for (int i = 0; i < n; i++) {
    Serial.printf("%2d  %-18s  %2d  %4d  %s\n", i + 1, WiFi.SSID(i).c_str(),
                  (int)WiFi.channel(i), (int)WiFi.RSSI(i),
                  WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "open" : "encrypted");
  }
  WiFi.scanDelete();             // free the memory the list took
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);           // a station: it listens and can join
  WiFi.disconnect();             // but it joins nothing yet
  delay(100);
  scan();
  last = millis();
}

void loop() {
  if (millis() - last >= 10000) { // every 10 s, without delay()
    last = millis();
    scan();
  }
}
