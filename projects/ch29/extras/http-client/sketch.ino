// Fetching a page from the internet: the ESP32 as an HTTP client.
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Velxio-GUEST";   // Velxio's open network
const char* password = "";           // an open network has no password
const char* url = "http://example.com/";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(250);
  Serial.printf("Connected as %s\n", WiFi.localIP().toString().c_str());

  HTTPClient http;
  http.begin(url);                   // the host, port 80, and the path /
  int code = http.GET();             // send the request, read the status line
  Serial.printf("GET %s -> %d\n", url, code);
  if (code > 0) {                    // a negative code: no connection
    String page = http.getString();  // the body of the response
    int a = page.indexOf("<title>");
    int b = page.indexOf("</title>");
    Serial.printf("%d bytes, title: %s\n", (int)page.length(),
                  page.substring(a + 7, b).c_str());
  }
  http.end();                        // close the connection
}

void loop() {}
